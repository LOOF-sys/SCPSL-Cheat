#pragma once

class ResourceFolder;

class ResourceFile {
public:
	const char* Name = nullptr;
	ResourceFolder* Parent = nullptr;

	size_t Size = 0;
	unsigned char* Data = nullptr;
};

class ResourceFolder {
public:
	const char* Name = nullptr;
	ResourceFolder* Parent = nullptr;

	size_t FolderCount = 0;
	size_t FileCount = 0;

	ResourceFolder** Folders = nullptr;
	ResourceFile** Files = nullptr;

	ResourceFolder** GetFolders(size_t* numFolders) {
		*numFolders = FolderCount;

		return Folders;
	}
	ResourceFolder* GetFolder(const char* name) {
		for (size_t i = 0; i < FolderCount; i++)
			if (!strcmp(Folders[i]->Name, name))
				return Folders[i];

		return nullptr;
	}

	ResourceFile** GetFiles(size_t* numFiles) {
		*numFiles = FileCount;

		return Files;
	}
	ResourceFile* GetFile(const char* name) {
		for (size_t i = 0; i < FileCount; i++)
			if (!strcmp(Files[i]->Name, name))
				return Files[i];

		return nullptr;
	}
};

class FileBundler {
private:
	__forceinline char ReadByte() {
		return XorKey ^ m_Data[m_ReadPos++];
	}
	__forceinline bool ReadBool() {
		return ReadByte() == 1;
	}

	inline unsigned char* ReadBytes(size_t num, size_t offset = 0) {
		unsigned char* buffer = new unsigned char[num + offset];

		for (size_t i = 0; i < num; i++)
			buffer[i] = ReadByte();

		return buffer;
	}

	inline int ReadInt32() {
		unsigned char* bytes = ReadBytes(4);

		return (bytes[3] << 24) + (bytes[2] << 16) + (bytes[1] << 8) + bytes[0];
	}

	__forceinline char* ReadString() {
		int strLen = ReadInt32();

		return (char*)ReadBytes(strLen);
	}

	__forceinline ResourceFile* ReadFile(ResourceFolder* parent) {
		ResourceFile* file = new ResourceFile();
		file->Name = ReadString();
		file->Parent = parent;

		bool compressed = ReadBool();
		int size = ReadInt32();

		file->Size = size;
		if (size == 0)
			return file;

		unsigned char* buffer = ReadBytes(size, 1);
		if (compressed) {
			//TODO: make a decompressor
		} else file->Data = buffer;

		return file;
	}

	ResourceFolder* DecodeFolder(ResourceFolder* parent = nullptr) {
		ResourceFolder* folder = new ResourceFolder();
		folder->Name = ReadString();
		folder->Parent = parent;

		size_t folderCount;
		folder->FolderCount = folderCount = ReadInt32();
		ResourceFolder** folders = new ResourceFolder*[folderCount];

		for (size_t i = 0; i < folderCount; i++) {
			folders[i] = DecodeFolder(folder);
		}

		folder->Folders = folders;

		size_t fileCount;
		folder->FileCount = fileCount = ReadInt32();
		ResourceFile** files = new ResourceFile*[fileCount];

		for (size_t i = 0; i < fileCount; i++) {
			files[i] = ReadFile(folder);
		}

		folder->Files = files;

		return folder;
	}

public:
	FileBundler(unsigned char* data) {
		m_Data = data;
		XorKey = ReadByte();

		MainFolder = DecodeFolder();
	}
	
	// Folders
	ResourceFolder** GetFolders(size_t* numFolders) {
		return MainFolder->GetFolders(numFolders);
	}
	ResourceFolder* GetFolder(const char* name) {
		return MainFolder->GetFolder(name);
	}

	// Files
	ResourceFile** GetFiles(size_t* numFiles) {
		return MainFolder->GetFiles(numFiles);
	}
	ResourceFile* GetFile(const char* name) {
		return MainFolder->GetFile(name);
	}

private:
	size_t m_ReadPos = 0;

	unsigned char XorKey = 0;
	unsigned char* m_Data = nullptr;

	ResourceFolder* MainFolder = nullptr;
};