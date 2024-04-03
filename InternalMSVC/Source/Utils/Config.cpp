#include "../Source.hpp"

#include <fstream>
#include <filesystem>

#pragma region Types & Definitons

enum EntryType : char {
	EntryType_Basic,
	EntryType_Color,
	EntryType_Keybind
};
// sizeof(Entry) + entry.dataLen
// The maximum size of data array should be 64
struct Entry {
	void* ptr;
	void* callback;
	size_t ptrSize : 4;
	EntryType type : 4;

	byte dataLen;
	byte allocLen;
	byte data[0 /*64*/];
};

// These are located inside HKCU
#define SUBKEY "ZaJedna"
#define REG_PATH "Software\\ZaJedna"
#define CONFIG_VALUE "CfgDir"
#define DEFAULT_ALLOC 64
#define mapType std::map<uint64_t, Entry*>

#pragma endregion
#pragma region Variables

bool Config::IsDirectorySet = false;
bool Config::IsRegDirSet = false;
bool Config::IsRegOpened = false;

static HKEY configKey = nullptr;
static char* configDir = nullptr;
static DWORD dirSize = 0;

static bool m_bUpdatingCfgs = false;
static size_t configCnt = 0;
static size_t lastConfigCnt = 0;
static char** configsList = nullptr;
static char** lastConfigsList = nullptr;

static mapType entries;

#pragma endregion
#pragma region Functions

__forceinline uint64_t ParseHash(byte* data) {
	return *(uint64_t*)data;
}
void ParseBasicData(byte* data, size_t len, size_t size, void* ptr) {
	if (size > len) {
#if !PRODUCTION
		logger->Error("Ptr bigger than data len");
#endif
		return;
	}

	for (size_t i = 0; i < size; i++)
		((byte*)ptr)[i] = data[i];

	//*ptr = *(T*)data;
}
void ParseColorData(byte* data, size_t len, Color* col) {
	size_t s = sizeof(float);
	ParseBasicData(data, len -= s, s, &col->r);
	ParseBasicData(data + s, len -= s, s, &col->g);
	ParseBasicData(data + s * 2, len -= s, s, &col->b);
	ParseBasicData(data + s * 3, len -= s, s, &col->a);

	col->InvalidateBrushes();
}
void ParseKeybindData(byte* data, size_t len, Keybind* ptr) {
	/*size_t s = sizeof(int);
	ParseBasicData(data, len -= s, s, &ptr->Key);
	ParseBasicData(data + s, len -= s, s, &ptr->KeyState);*/
}

// All allocations from these functions need to be cleared after the config has been written
byte* WriteBasicData(void* ptr, size_t size, size_t* len) {
	if (!ptr) {
		*len = 0;
		return nullptr;
	}

	byte* data = new byte[*len = (size + 1)];
	data[0] = (byte)size;
	memcpy(data + 1, ptr, size);

	return data;
}
byte* WriteColorData(Color* ptr, size_t* len) {
	if (!ptr) {
		*len = 0;
		return nullptr;
	}

	byte* data = new byte[*len = ((sizeof(float) * 4) + 1)];
	data[0] = (byte)(sizeof(float) * 4);
	memcpy(data + 1, &ptr->r, sizeof(float) * 4);

	return data;
}
byte* WriteKeybindData(Keybind* ptr, size_t* len) {
	/*if (!ptr) {
		*len = 0;
		return nullptr;
	}

	byte* data = new byte[*len = ((sizeof(int) * 2) + 1)];
	data[0] = (byte)sizeof(int) * 2;
	memcpy(data + 1, &ptr->Key, sizeof(int));
	memcpy(data + 1 + sizeof(int), &ptr->KeyState, sizeof(int));

	return data;*/

	return nullptr;
}

__forceinline char* AppendFilename(char* name, size_t nlen, bool addExt = false) {
	size_t len = dirSize + 1 + nlen; // DirSize already has +1 as null term
	if (addExt)
		len += 6;

	char* path = new char[len];
	memset(path, 0, len);

	memcpy(path, configDir, dirSize - 1);
	memcpy(path + (dirSize - 1), "\\", 1 * sizeof(char));
	memcpy(path + dirSize, name, nlen);
	if (addExt)
		memcpy(path + dirSize + nlen, ".zjcfg", 6 * sizeof(char));

	return path;
}

#pragma endregion


void Config::InitReg() {
	if (!configDir)
		configDir = new char[1024]; // Allocate 1Kb for the path

	if (configKey)
		return;

	LSTATUS status = RegOpenKeyExA(
		HKEY_CURRENT_USER,
		REG_PATH,
		0,
		KEY_READ | KEY_WRITE,
		&configKey
	);

	if (status != ERROR_SUCCESS)
		if (status == ERROR_FILE_NOT_FOUND)
			return;
		else {
			RegCloseKey(configKey);
			configKey = nullptr;
			return;
		}

	status = RegGetValueA(
		configKey,
		0,
		CONFIG_VALUE,
		RRF_RT_REG_SZ | RRF_ZEROONFAILURE,
		0,
		0,
		0
	);
	if (status == ERROR_SUCCESS)
		IsDirectorySet = true;

	IsRegDirSet = true;
	IsRegOpened = true;
}
bool Config::CreateRegKey() {
	if (configKey)
		return true;

	LSTATUS status = RegCreateKeyExA(
		HKEY_CURRENT_USER,
		REG_PATH,
		0,
		0,
		0,
		KEY_READ | KEY_WRITE,
		0,
		&configKey,
		0
	);
	if (status == ERROR_SUCCESS) {
		if (dirSize != 0) {
			RegSetValueExA(
				configKey,
				CONFIG_VALUE,
				0,
				REG_SZ,
				(BYTE*)configDir,
				dirSize
			);
		}

		IsRegDirSet = true;
		IsRegOpened = true;
		return true;
	}

	configKey = nullptr;
	return false;
}
void Config::CloseReg() {
	if (!configKey)
		return;

	RegCloseKey(configKey);
	IsRegOpened = false;
	configKey = nullptr;
}
void Config::DeleteReg() {
	if (!configKey) {
		InitReg(); // Try and get the key
		if (!configKey)
			return;
	}

	HKEY software = nullptr;
	LSTATUS status = RegOpenKeyExA(
		HKEY_CURRENT_USER,
		"Software",
		0,
		KEY_READ | KEY_WRITE,
		&software
	);
	if (!software || status != ERROR_SUCCESS)
		return;

	CloseReg(); // Close our key

	RegDeleteKeyExA(software, SUBKEY, KEY_READ | KEY_WRITE, 0);
	RegCloseKey(software);

	IsRegDirSet = false;
}

void Config::SetConfigDir(char* dir) {
	configDir = dir;
	dirSize = Functions::strlen(configDir, 1023) + 1;

	if (dir)
		IsDirectorySet = true;
	else IsDirectorySet = false;

	if (configKey) {
		RegSetValueExA(
			configKey,
			CONFIG_VALUE,
			0,
			REG_SZ,
			(BYTE*)configDir,
			dirSize
		);
	}
}
void Config::SetConfigDir(wchar_t* dir) {
	if (!dir) {
		SetConfigDir((char*)nullptr);
		return;
	}

	size_t len = Functions::wstrlen(dir, 1023) + 1;
	for (size_t i = 0; i < len; i++)
		configDir[i] = (char)dir[i];

	SetConfigDir(configDir);
}
char* Config::GetConfigDir(size_t* len) {
	if (!len)
		return (char*)"";

	if (configKey && dirSize == 0) {
		DWORD size = 1024;
		LSTATUS status = RegGetValueA(
			configKey,
			0,
			CONFIG_VALUE,
			RRF_RT_REG_SZ | RRF_ZEROONFAILURE,
			0,
			configDir,
			&size
		);
		if (status != ERROR_SUCCESS)
			return (char*)"";

		IsDirectorySet = true;
		dirSize = size;
	}
	else if (!configKey && !IsDirectorySet) {
		*len = 0;
		return (char*)"";
	}

	*len = dirSize;
	return configDir;
}
char*** Config::GetConfigs(size_t* cfgs) {
	if (!cfgs)
		return nullptr;

	while (m_bUpdatingCfgs)
		Sleep(1);

	if (configsList) {
		*cfgs = configCnt;
		return &configsList; // Just to avoid crashing
	}

	if (lastConfigsList) {
		*cfgs = lastConfigCnt;
		return &lastConfigsList; // Just to avoid crashing
	}
	
	return nullptr;
}

bool Config::LoadConfig(char* name) {
	size_t nlen = Functions::strlen(name);
	if (nlen <= 2)
		return false;

	if (dirSize <= 0)
		return false;

	char* path = AppendFilename(name, nlen);
	std::ifstream cfg;
	cfg.open(path, std::ios::in | std::ios::binary | std::ios::ate);
	if (!cfg.is_open()) {
		delete[] path;
		return false;
	}

	size_t size = cfg.tellg();
	cfg.seekg(0, std::ios::beg);

	while (size >= sizeof(uint64_t) + 1) {
		byte* hdata = new byte[sizeof(uint64_t)];
		cfg.read((char*)hdata, sizeof(uint64_t));
		uint64_t hash = ParseHash(hdata);
		delete[] hdata;
		size -= sizeof(uint64_t);

		byte dataSize = 0;
		cfg.read((char*)&dataSize, 1);
		size -= 1;
		
		Entry* ent = entries[hash];
		if (ent) {
			if (ent->allocLen < dataSize) {
				Entry* ent2 = (Entry*)malloc(sizeof(Entry) + dataSize);
				memcpy(ent2, ent, sizeof(Entry));
				ent2->allocLen = dataSize;
				free(ent);

				ent = ent2;
				entries[hash] = ent;
#if !PRODUCTION
				logger->Warn("Needed a realloc");
#endif // !PRODUCTION
			}

			ent->dataLen = dataSize;
			cfg.read((char*)ent->data, dataSize);

			// Set ptr data
			if (ent->ptr) {
				switch (ent->type)
				{
					case EntryType_Basic:
						ParseBasicData(ent->data, dataSize, ent->ptrSize + 1, ent->ptr);
						break;
					case EntryType_Color:
						ParseColorData(ent->data, dataSize, (Color*)ent->ptr);
						break;
					case EntryType_Keybind:
						ParseKeybindData(ent->data, dataSize, (Keybind*)ent->ptr);
						break;
				}

				typedef void(__stdcall* fCallback)();
				if (ent->callback)
					((fCallback)ent->callback)();
			}

			size -= dataSize;
			continue;
		}

		ent = (Entry*)malloc(sizeof(Entry) + dataSize);
		ent->dataLen = dataSize;
		ent->allocLen = dataSize;
		cfg.read((char*)ent->data, dataSize);
		size -= dataSize;
	}
	if (size > 0) {
#if !PRODUCTION
		logger->Warn("Config file was not read fully!");
#else
		logger->Warn("Err: 0xcf9");
#endif // !PRODUCTION
	}

	cfg.close();

	delete[] path;
	return true;
}
bool Config::SaveConfig(char* name, bool addExt) {
	size_t nlen = Functions::strlen(name);
	if (nlen <= 2)
		return false;

	if (dirSize <= 0)
		return false;

	char* path = AppendFilename(name, nlen, addExt);
	std::ofstream cfg;
	cfg.open(path, std::ios::out | std::ios::binary | std::ios::trunc);
	if (!cfg.is_open()) {
		delete[] path;
		return false;
	}

	for (mapType::iterator it = entries.begin(); it != entries.end(); it++) {
		uint64_t hash = it->first;
		Entry* ent = it->second;
		if (!ent)
			continue;

		size_t len = 0;
		byte* data = nullptr;
		switch (ent->type)
		{
			case EntryType_Basic:
				data = WriteBasicData(ent->ptr, ent->ptrSize + 1 /*This allows us to have 16 byte values*/, &len);
				break;
			case EntryType_Color:
				data = WriteColorData((Color*)ent->ptr, &len);
				break;
			case EntryType_Keybind:
				data = WriteKeybindData((Keybind*)ent->ptr, &len);
				break;
		}
		if (!data)
			continue;

		cfg.write((char*)&hash, sizeof(uint64_t));
		cfg.write((char*)data, len);

		delete[] data;
	}

	cfg.close();

	delete[] path;
	return true;
}
bool Config::DeleteConfig(char* name) {
	size_t nlen = Functions::strlen(name);
	if (nlen <= 2)
		return false;

	if (dirSize <= 0)
		return false;

	char* path = AppendFilename(name, nlen);
	int c = std::remove(path);
	if (c != 0) {
		delete[] path;
		return false;
	}

	delete[] path;
	return true;
}
void Config::RefreshConfigs() {
	if (!IsDirectorySet || dirSize <= 0)
		return;

	if (lastConfigsList) {
		char** list = lastConfigsList;
		lastConfigsList = nullptr;

		for (size_t i = 0; i < lastConfigCnt; i++)
			delete[] list[i];

		delete[] list;
	}
	lastConfigsList = configsList;
	lastConfigCnt = configCnt;
	configsList = nullptr;

	m_bUpdatingCfgs = true;

	std::vector<std::string> files;
	for (const auto& entry : std::filesystem::directory_iterator(configDir))
		files.push_back(entry.path().filename().string());

	configCnt = files.size();
	char** tmp = new char*[configCnt];
	for (size_t i = 0; i < configCnt; i++) {
		std::string str = files.at(i);

		size_t len = str.length();
		char* cstr = new char[len + 1];
		memset(cstr, 0, len + 1);
		memcpy(cstr, str.c_str(), len);

		tmp[i] = cstr;
	}

	configsList = tmp;

	m_bUpdatingCfgs = false;
}

//TODO: If the hash already exists, check if its a config loaded before the entry was added
void Config::AddEntry(uint64_t hash, void* ptr, size_t ptrSize, void* callback) {
	if (ptrSize == 0)
		return;

	Entry* ent = entries[hash];
	if (ent) {
#if !PRODUCTION
		logger->Warn("Collision in AddEntry");
#endif
		return;
	}

	ent = (Entry*)malloc(sizeof(Entry) + DEFAULT_ALLOC);
	ent->ptr = ptr;
	ent->callback = callback;
	ent->ptrSize = ptrSize - 1;
	ent->type = EntryType_Basic;
	ent->allocLen = DEFAULT_ALLOC;

	entries[hash] = ent;
}
void Config::AddColorEntry(uint64_t hash, Color* ptr, void* callback) {
	Entry* ent = entries[hash];
	if (ent) {
#if !PRODUCTION
		logger->Warn("Collision in AddColorEntry");
#endif
		return;
	}

	ent = (Entry*)malloc(sizeof(Entry) + DEFAULT_ALLOC);
	ent->ptr = ptr;
	ent->callback = callback;
	ent->type = EntryType_Color;
	ent->allocLen = DEFAULT_ALLOC;

	entries[hash] = ent;
}
void Config::AddKeybindEntry(uint64_t hash, Keybind* ptr, void* callback) {
	Entry* ent = entries[hash];
	if (ent) {
#if !PRODUCTION
		logger->Warn("Collision in AddKeybindEntry");
#endif
		return;
	}

	ent = (Entry*)malloc(sizeof(Entry) + DEFAULT_ALLOC);
	ent->ptr = ptr;
	ent->callback = callback;
	ent->type = EntryType_Keybind;
	ent->allocLen = DEFAULT_ALLOC;

	entries[hash] = ent;
}

/*void** Config::GetEntryUnk(uint64_t hash) {
	//TODO
	return nullptr;
}
template<typename T>
T** Config::GetEntry(uint64_t hash) {
	return (T**)GetEntryUnk(hash);
}
void Config::GetColorEntry(uint64_t hash, Color* ptr) {
	// TODO
}
void Config::GetKeybindEntry(uint64_t hash, Keybind* ptr) {
	//TODO
}*/