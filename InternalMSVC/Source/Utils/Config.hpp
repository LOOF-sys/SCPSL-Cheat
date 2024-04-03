#pragma once

class Color;
class Keybind;

namespace Config {
	extern bool IsDirectorySet;
	extern bool IsRegDirSet;
	extern bool IsRegOpened;

	void InitReg();
	bool CreateRegKey();
	void CloseReg();
	void DeleteReg();

	void SetConfigDir(char* dir);
	void SetConfigDir(wchar_t* dir);
	char* GetConfigDir(size_t* len);
	char*** GetConfigs(size_t* cfgs);

	bool LoadConfig(char* name);
	bool SaveConfig(char* name, bool addExt = false);
	bool DeleteConfig(char* name);
	void RefreshConfigs();

	// This should be used for basic types
	// Callback will be called when ptr is set
	void AddEntry(uint64_t entryHash, void* ptr, size_t ptrSize, void* callback = nullptr);
	template<typename T>
	void AddEntry(uint64_t entryHash, T* ptr, void* callback = nullptr) {
		AddEntry(entryHash, ptr, sizeof(T), callback);
	}
	void AddColorEntry(uint64_t entryHash, Color* ptr, void* callback = nullptr);
	void AddKeybindEntry(uint64_t entryHash, Keybind* ptr, void* callback = nullptr);

	// Recommended to use these functions only once
	/*void** GetEntryUnk(uint64_t entryHash);
	template<typename T>
	T** GetEntry(uint64_t entryHash);
	void GetColorEntry(uint64_t entryHash, Color*);
	void GetKeybindEntry(uint64_t entryHash, Keybind* ptr);*/
}