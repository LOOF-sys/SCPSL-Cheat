#pragma once
#include <Windows.h>
#include <iostream>
#include <Psapi.h>
#include <map>

#include "minhook/hde/hde32.h"
#include "minhook/hde/hde64.h"

#ifdef _M_X64
#define hde_disasm(addr, dt) hde64_disasm((void*)addr, &dt)
#define hdes hde64s
#define IS_X64 1
#else
#define hde_disasm(addr, dt) hde32_disasm((void*)addr, &dt)
#define hdes hde32s
#define IS_X64 0
#endif

#include "Utils/Memory.hpp"

#include "../Includes/Il2CppWrapV2.h"
#include "../Includes/IL2CppExports.h"

#include "Storage/ImageStr.hpp"
#include "Storage/ClassStr.hpp"