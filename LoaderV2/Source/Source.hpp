#pragma once

#include <Windows.h>
#include <iostream>
#include <vector>
#include <map>

#include <d3d11.h>
#include <dxgi.h>
#pragma comment(lib, "d3d11.lib")

#include <InjectorData.hpp>
#include <FileBundler.hpp>
#include "Bundled/FileBundlerOutput.h"
#include "../resource.h"

#define IMGUI_DEFINE_MATH_OPERATORS
#include "imgui/imgui.h"
#include "imgui/imgui_user.h"
#include "imgui/imgui_internal.h"
#include "imgui/imgui_impl_dx11.h"
#include "imgui/imgui_impl_win32.h"

#include "imguianim/AbstractAnimation.h"
#include "imguianim/ImVec4Anim.h"

#define VALID_CHARS_LEN 74
const char ValidChars[VALID_CHARS_LEN + 1] = "!#%&0123456789:<=>ABCDEFGHIJKLMNOPQRSTUVWXYZ[]abcdefghijklmnopqrstuvwxyz{}";
int GetRandomNumber(int lb = 0, int ub = INT_MAX);
void GenerateRandomChars(wchar_t* buff, size_t len);
float Clamp(float val, float min, float max);

#include "Utils/LoginManager.hpp"

extern FileBundler* bundler;