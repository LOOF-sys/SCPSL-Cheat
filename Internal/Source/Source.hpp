#include <iostream>
#include <string>
#include <windows.h>
#include <TlHelp32.h>
#include <Psapi.h>
#include <thread>

#define ARRAYSIZE(array) sizeof(array) / sizeof(array[0]);	
#define allocatewt(type, size) (type)VirtualAlloc(NPTR, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE) // "wt" stands for With Type so you can auto cast it
#define allocate(size) VirtualAlloc(NPTR, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE)
#define IMAGE_FIRST_SECTION(NTHeader) (PIMAGE_SECTION_HEADER)((uint64_t)NTHeader + FIELD_OFFSET(IMAGE_NT_HEADERS, OptionalHeader) + NTHeader->FileHeader.SizeOfOptionalHeader)
#define Invalid(Value) (uint64_t)Value == 0xffffffffffffffff || !Value

// pasted from https://www.unknowncheats.me/forum/anti-cheat-bypass/253247-instrumentation-callbacks.html
using CallbackFn = void(*)();
typedef struct _PROCESS_INSTRUMENTATION_CALLBACK_INFORMATION
{
	ULONG Version;
	ULONG Reserved;
	CallbackFn Callback;
} PROCESS_INSTRUMENTATION_CALLBACK_INFORMATION, *PPROCESS_INSTRUMENTATION_CALLBACK_INFORMATION;