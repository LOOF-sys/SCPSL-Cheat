#include <iostream>
#include <string>
#include <windows.h>
#include <TlHelp32.h>
#include <Psapi.h>
#include <vector>
#include <thread>

namespace Functions
{
	void InitalizeFunctions(PVOID BaseAddress);
	uintptr_t mbstowcs(wchar_t* Destination, const char* Source, uintptr_t length);
	uintptr_t wcstombs(char* Destination, wchar_t* Source, uintptr_t length);
	HMODULE GetModuleHandleA(LPCSTR ModuleName);
	HMODULE GetModuleHandleW(LPCWSTR ModuleName);
	PVOID GetProcAddress(HMODULE Module, LPCSTR RoutineName);

	template <typename AutoType>
	__forceinline void ReformatVector(std::vector<AutoType>& Vector, uint64_t MaxSize)
	{
		if (Vector.size() <= MaxSize) return;
		std::vector<AutoType> OldVector = Vector;
		uint64_t Size = Vector.size(); Vector.clear();
		for (uint64_t i = (Size - MaxSize) + 1; i < OldVector.size(); i++)
		{
			Vector.push_back(OldVector[i]);
		}
		OldVector.clear();
	}
}