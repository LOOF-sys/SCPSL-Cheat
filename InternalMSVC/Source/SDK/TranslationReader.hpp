#pragma once

class TranslationReader {
public:
	static Il2CppWrapClass* GetClass();

	/*
	* keyName - name of the file the needed text is in
	* idx - position/line of the file
	* str - a ptr to our string
	*/
	static bool TryGet(const char* keyName, int idx, /*out*/ Il2CppWrapString** str);

	// Just a small wrapper around TryGet and returns a modified ptr
	static wchar_t* GetItemName(int idx, uint32_t* len, bool isItemType = false);
};