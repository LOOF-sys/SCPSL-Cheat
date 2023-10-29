#include <iostream>
#include <string>
#include <windows.h>
#include <TlHelp32.h>
#include <Psapi.h>
#include <thread>
#include <vector>
#include <d3d11.h>

#include <il2cppwrap/Il2CppWrapV2.h>

#include "GameAssembly/GameAssembly.hpp"

#pragma region SDKs

#include <sdklib/Vector3.hpp>
#include <sdklib/Component.hpp>
#include <sdklib/HashSet.hpp>
#include <sdklib/Transform.hpp>
#include <sdklib/GameObject.hpp>

#pragma endregion

#if (defined __clang__)
#pragma clang diagnostic ignored "-Wdeprecated-register"
#pragma clang diagnostic ignored "-Winvalid-token-paste"
#pragma clang diagnostic ignored "-Wc++11-narrowing"
#endif

#undef ARRAYSIZE
#undef IMAGE_FIRST_SECTION
#define ARRAYSIZE(array) sizeof(array) / sizeof(array[0]);	
#define IMAGE_FIRST_SECTION(NTHeader) (PIMAGE_SECTION_HEADER)((uint64_t)NTHeader + FIELD_OFFSET(IMAGE_NT_HEADERS, OptionalHeader) + NTHeader->FileHeader.SizeOfOptionalHeader)
#define Invalid(Value) ((uint64_t)Value == 0xffffffffffffffff || !Value)
#define FILE_SHARE_NONE 0
#define DEBUG_MODE 1
#define INCLUDED_INTO_MAIN 1

#if (defined _M_X64)
#define MAX_ADDRESS_SPACE 0x7FFFFFFFFFFF
#else
#define MAX_ADDRESS_SPACE 0xFFFFFFFF
#endif