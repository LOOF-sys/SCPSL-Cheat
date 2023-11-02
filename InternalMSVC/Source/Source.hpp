#pragma once

#if (defined _M_X64)
#define MAX_ADDRESS_SPACE 0x7FFFFFFFFFFF
#else
#define MAX_ADDRESS_SPACE 0xFFFFFFFF
#endif

#include <Windows.h>
#include <assert.h>
#include <iostream>
#include <Psapi.h>
#include <thread>
#include <vector>

#include <ntdll.h>

#pragma region Direct X

#include <d3d11.h>
// There will be more

#pragma endregion

#pragma region Libraries

#include "../Libraries/minhook/MinHook.h"

#include "../Libraries/imgui/imgui.h"
#include "../Libraries/imgui/imgui_impl_dx11.h"
#include "../Libraries/imgui/imgui_impl_win32.h"

#pragma endregion

#pragma region Il2Cpp

#include <Il2Cpp/Il2CppWrapV2.h>

#include <SDKLib/Vector3.hpp>
#include <SDKLib/HashSet.hpp>
#include <SDKLib/Component.hpp>
#include <SDKLib/Transform.hpp>
#include <SDKLib/GameObject.hpp>

// SDK extensions
#include "SDK/ReferenceHub.hpp"

#pragma endregion

#include "Globals.hpp"
#include "Logger.hpp"

// Utils
#include "Utils/Functions.hpp"
#include "Utils/D3DUtils.hpp"
#include "Utils/Mouse.hpp"
#include "Utils/Keybind.hpp"

// Hooks
#include "Hooks/Misc.hpp"
#include "Hooks/DirectX.hpp"

// UI
#include "Interface/Menu.hpp"

extern Il2CppContext* i2c_ctx;