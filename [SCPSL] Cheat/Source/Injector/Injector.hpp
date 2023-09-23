/*
* Pasted from https://github.com/TheCruZ/Simple-Manual-Map-Injector/tree/master/Manual%20Map%20Injector modified for human readability
* this is most likely pasted from GuidedHacking but this guy copied it pixel for pixel so it actually works
*/

#pragma once

#include <Windows.h>
#include <iostream>
#include <fstream>
#include <TlHelp32.h>
#include <stdio.h>
#include <string>

using LoadLibraryA_t = HINSTANCE(WINAPI*)(const char* lpLibFilename);
using GetProcAddress_t = FARPROC(WINAPI*)(HMODULE hModule, LPCSTR lpProcName);
using DllMain_t = BOOL(WINAPI*)(void* hDll, DWORD dwReason, void* pReserved);

#ifdef _WIN64
using RtlAddFunctionTable_t = BOOL(WINAPIV*)(PRUNTIME_FUNCTION FunctionTable, DWORD EntryCount, DWORD64 BaseAddress);
#endif

struct MANUAL_MAPPING_DATA
{
	LoadLibraryA_t LoadLibraryA;
	GetProcAddress_t GetProcAddress;
#ifdef _WIN64
	RtlAddFunctionTable_t RtlAddFunctionTable;
#endif
	PBYTE pbase;
	HMODULE hMod;
	DWORD fdwReasonParam;
	LPVOID reservedParam;
	BOOL SEHSupport;
};


//Note: Exception support only x64 with build params /EHa or /EHc
bool ManualMapDll(HANDLE hProc, BYTE* pSrcData, SIZE_T FileSize, bool ClearHeader = true, bool ClearNonNeededSections = true, bool AdjustProtections = true, bool SEHExceptionSupport = true, DWORD fdwReason = DLL_PROCESS_ATTACH, LPVOID lpReserved = 0);
void __stdcall Shellcode(MANUAL_MAPPING_DATA* pData);