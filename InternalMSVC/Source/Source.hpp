#pragma once

#if (defined _M_X64)
#define MAX_ADDRESS_SPACE 0x7FFFFFFFFFFF
#else
#define MAX_ADDRESS_SPACE 0xFFFFFFFF
#endif

// Major Minor
#define VERSION_WITHOUT_BUILD "1.0"
#define PRODUCTION 0

#include <Windows.h>
#include <intrin.h>
#include <assert.h>
#include <iostream>
#include <Psapi.h>
#include <thread>
#include <vector>
#include <chrono>
#include <ctime>

#include <ntdll.h>
#include <InjectorData.hpp>

#define PI 3.14159265359
#define Deg2Rad (PI/180)
#define Rad2Deg (180/PI)
#define RGBAToNormal(r, g, b, a) r / 255.f, g / 255.f, b / 255.f, a / 255.f

float Clamp(float val, float min, float max);
constexpr uint64_t hashWideString(const wchar_t* str) {
    uint64_t hash = 0x811c9dc5;

    while (*str) {
        char c1 = (char)*str;
        char c2 = (char)*(((char*)str) + 1);
        str++;

        hash ^= (c1 ^ c2);
        hash *= 0x1000193;
    }

    return hash;
}
constexpr uint64_t encodeString(const wchar_t* str) {
    uint16_t len = 0;
    while (*(str + len))
        len++;

    uint64_t res = (uint64_t)str;
    res |= (uint64_t)len << 47;

    return res;
}
const wchar_t* decodeString(uint64_t data, uint32_t* len);

#pragma region Direct X

#include <d3d11.h>

#include <dxgi.h>
#include <dxgitype.h>

#include <d2d1.h>
#include <d2d1helper.h>

#include <wincodec.h>
#include <dwrite.h>

#include <xaudio2.h>

#pragma endregion

#pragma region Libraries

#include "../Libraries/minhook/MinHook.h"

#include "../Libraries/imgui/imgui.h"
#include "../Libraries/imgui/imgui_internal.h"
#include "../Libraries/imgui/imgui_impl_dx11.h"
#include "../Libraries/imgui/imgui_impl_win32.h"

#include <FileBundler.hpp>
#include "Bundled/FileBundlerOutput.h"

#define STB_IMAGE_IMPLEMENTATION
// You need to include this inside each source file you want to use stbi in
//#include <stb_image.h>

#pragma endregion

#pragma region Il2Cpp

#include <Il2Cpp/Il2CppWrapV2.h>

#define IMG_ASMCS "Assembly-CSharp.dll"
#define IMG_UECore "UnityEngine.CoreModule.dll"
#define IMG_UEPhysics "UnityEngine.PhysicsModule.dll"

#define NS_EMPTY I2CHS("")
#define NS_UEngine I2CHS("UnityEngine")

#include <SDKLib/Vector3.hpp>
#include <SDKLib/HashSet.hpp>
#include <SDKLib/Component.hpp>
#include <SDKLib/Transform.hpp>
#include <SDKLib/GameObject.hpp>
//#include "SDK/UnityEngine/UEObject.hpp"
//#include "SDK/UnityEngine/GameObject.hpp"
#include "SDK/UnityEngine/Collider.hpp"
#include "SDK/Dictionary.hpp"

// SDK extensions
#include "SDK/UnityEngine/Vector2.hpp"
#include "SDK/UnityEngine/Bounds.hpp"
#include "SDK/UnityEngine/Camera.hpp"
#include "SDK/UnityEngine/Material.hpp"
#include "SDK/UnityEngine/Shader.hpp"
#include "SDK/UnityEngine/Renderer.hpp"
#include "SDK/UnityEngine/Quaternion.hpp"
#include "SDK/UnityEngine/Input.hpp"
#include "SDK/UnityEngine/CharacterController.hpp"

#include "SDK/Mirror/NetworkClient.hpp"
#include "SDK/Mirror/NetworkBehaviour.hpp"

#include "SDK/CentralAuth/AuthManager.hpp"

#include "SDK/PlayerRoles/PlayerRoleBase.hpp"
#include "SDK/PlayerRoles/PlayerRoleManager.hpp"

#include "SDK/PlayerRoles/CharacterModel.hpp"
#include "SDK/PlayerRoles/FPC/FPMM.hpp"
#include "SDK/PlayerRoles/Voice/StandardVoiceModule.hpp"

#include "SDK/RelPos/WaypointBase.hpp"
#include "SDK/RelPos/RelativePosition.hpp"

#include "SDK/ItemCategory.hpp"
#include "SDK/InvSys/Inventory.hpp"
#include "SDK/InvSys/Items/FirearmStatus.hpp"
#include "SDK/InvSys/Items/ItemIdentifier.hpp"
#include "SDK/InvSys/Items/ItemDescriptionType.hpp"
#include "SDK/InvSys/Items/ItemBase.hpp"
#include "SDK/InvSys/Msgs/ShotMessage.hpp"
#include "SDK/PlayerRoles/Msgs/FpcSyncData.hpp"
#include "SDK/InvSys/ItemLoader.hpp"
#include "SDK/Interactables/DoorVariant.hpp"

#include "SDK/StatusEffectBase.hpp"
#include "SDK/TranslationReader.hpp"
#include "SDK/NicknameSync.hpp"
#include "SDK/ReferenceHub.hpp"
#include "SDK/HitboxIdent.hpp"
#include "SDK/RoundSummary.hpp"
#include "SDK/NewInput.hpp"

#pragma endregion

#include "Rendering/DXManager.hpp"
#include "Rendering/CustomRenderTarget.hpp"
#include "Rendering/D2DRenderer.hpp"

#include "Globals.hpp"
#include "Logger.hpp"

// Utils
#include "Utils/Functions.hpp"
#include "Utils/Memory.hpp"
#include "Utils/Mouse.hpp"
#include "Utils/Keybind.hpp"
#include "Utils/Color.hpp"
#include "Utils/XAudioUtils.hpp"
#include "Utils/ImGuiCallbacks.hpp"
#include "Utils/Config.hpp"

// Spoofer
#include "Spoofer/Spoofer.hpp"

// Hooks
#include "Hooks/Misc.hpp"
#include "Hooks/Unity.hpp"

// Features
#include "Features/Feature.hpp"
#include "Features/AudioFeature.hpp"
#include "Features/FeatureManager.hpp"
#include "Features/AudioManager.hpp"

///Internal
#include "Features/Internal/PlayerSettings.hpp"
/// Client
#include "Features/Client/Electrician.hpp"
#include "Features/Client/HitSound.hpp"
#include "Features/Client/VoiceToggle.hpp"
#include "Features/Client/NegativeBypass.hpp"
/// Movement
#include "Features/Movement/Noclip.hpp"
#include "Features/Movement/BHop.hpp"
#include "Features/Movement/BigStep.hpp"
/// Combat
#include "Features/Combat/RecoilReducer.hpp"
#include "Features/Combat/Aimbot.hpp"
#include "Features/Combat/Backtrack.hpp"
/// Visuals
#include "Features/Visuals/Ambient.hpp"
#include "Features/Visuals/ShowExits.hpp"
#include "Features/Visuals/PlayerESP.hpp"
#include "Features/Visuals/NoFog.hpp"
#include "Features/Visuals/PlayerList.hpp"
#include "Features/Visuals/ItemESP.hpp"
#include "Features/Visuals/CrosshairManager.hpp"
/// Audio
#include "Features/Audio/MicrophoneFuckery.hpp"
#include "Features/Audio/MicFakecrash.hpp"
#include "Features/Audio/ShitMic.hpp"
/// Debug
#include "Features/fDebug/DebugFeature.hpp"

// UI
#include "Interface/Menu.hpp"
#include "Interface/Explorer.hpp"
#include "Interface/FeatureView.hpp"

extern FileBundler* bundler;
extern Il2CppContext* i2c_ctx;
extern Keybind* panicKey;