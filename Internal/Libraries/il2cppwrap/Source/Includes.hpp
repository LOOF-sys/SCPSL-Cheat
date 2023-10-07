#pragma once
#include <Windows.h>
#include <iostream>
#include <Psapi.h>

#include "minhook/hde/hde32.h"
#include "minhook/hde/hde64.h"

#ifdef _M_X64
#define hde_disasm hde64_disasm
#define hdes hde64s
#else
#define hde_disasm hde32_disasm
#define hdes hde32s
#endif

#include "Utils/Memory.h"