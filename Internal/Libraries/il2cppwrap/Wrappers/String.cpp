#include "../Source.hpp"

static il2cpp_string_new sNew = nullptr;
static il2cpp_string_new_utf16 sNew16 = nullptr;

static std::vector<char*> m_vAllocations;

Il2CppWrapString* Il2CppWrapString::New(const char* str) {
	if (!sNew) {
		sNew = getExport(Il2CppContext::GetInstance(), il2cpp_string_new);
		if (!sNew)
			return nullptr;
	}

	return (Il2CppWrapString*)sNew(str);
}

void Il2CppWrapString::Clear() {
	for (char* ptr : m_vAllocations)
		if (ptr && (int)ptr != 0x8123) {
			delete[] ptr;
			ptr = nullptr;
		}
		else ptr = nullptr;

	m_vAllocations.clear();
}

wchar_t* Il2CppWrapString::GetString() {
	return &chars;
}
char* Il2CppWrapString::GetStringAnsi(bool trust) {
	//std::wcstombs()
	char* str = new char[len + 1];
	memset(str, 0, len + 1);
	if (!trust)
		m_vAllocations.push_back(str);

	wchar_t* cptr = &chars;
	for (int i = 0; i < len; i++)
		str[i] = cptr[i];

	return str;
}