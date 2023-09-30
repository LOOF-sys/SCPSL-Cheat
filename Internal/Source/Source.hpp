#include <iostream>
#include <string>
#include <windows.h>
#include <TlHelp32.h>
#include <Psapi.h>
#include <thread>

#if (defined __clang__)
#pragma clang diagnostic ignored "-Wdeprecated-register"
#pragma clang diagnostic ignored "-Winvalid-token-paste"
#endif

#undef ARRAYSIZE
#undef IMAGE_FIRST_SECTION
#define ARRAYSIZE(array) sizeof(array) / sizeof(array[0]);	
#define allocatewt(type, size) (type)VirtualAlloc(NPTR, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE) // "wt" stands for With Type so you can auto cast it
#define allocate(size) VirtualAlloc(NPTR, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE)
#define IMAGE_FIRST_SECTION(NTHeader) (PIMAGE_SECTION_HEADER)((uint64_t)NTHeader + FIELD_OFFSET(IMAGE_NT_HEADERS, OptionalHeader) + NTHeader->FileHeader.SizeOfOptionalHeader)
#define Invalid(Value) (uint64_t)Value == 0xffffffffffffffff || !Value
#define Assembly extern "C"
#define FILE_SHARE_NONE 0
#define DEBUG_MODE 1