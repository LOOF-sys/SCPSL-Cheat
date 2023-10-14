#include "..\Offsets\Offsets.hpp"
#include "..\Source.hpp"
#include "..\Functions\Functions.hpp"
#include "minhook/MinHook.h"
#include "il2cppwrap/Source/Includes.hpp"
#include "il2cppwrap/Includes/IL2CppStructs19_3.h"
#include "il2cppwrap/Includes/IL2CppExports.h"
#include "il2cppwrap/Includes/IL2CppWrap.h"
#include "..\Interface\Interface.hpp"
#include "sdk/il2cpp_sdk.hpp"

#if (DEBUG_MODE)
#define AlertDebugger(Text) Functions::ThrowDebugException(Text, 0);
#define AlertDebuggerInDepth(Text, ExtraInfo) Functions::ThrowDebugException(Text, ExtraInfo)
#define DisplayDebugInfo(Text) Functions::DebugInformation(Text);
#else
#define AlertDebugger(Text) 
#define AlertDebuggerInDepth(Text, ExtraInfo)
#endif
using namespace Il2CppWrap;

// structs
enum AIMING_AT;
struct ESP_SETTINGS // by default esp has boxes with team color, team name and usernames displayed
{
    bool TeamEsp;
    bool WeaponsEsp;
    bool AmmoEsp;
    bool MedkitEsp;
    bool Tracers;
    bool Skeletons;
};

// typedefs
using Il2CppFunction_t = PVOID(*)(PVOID This);
using GetMaxMovementSpeed_t = float(*)(PVOID This); // not called
using GetInaccuracy_t = float(*)(PVOID This); // not called
using VelocityForState_t = float(*)(PVOID This, PVOID State, PVOID Crouch);

// function pointers
Il2CppFunction_t GetPosition;
VelocityForState_t VelocityForState;

// hooks (for clang dumbassism sake, rename all variables linked to a hook the name of the function + the variable name)
bool VelocityForStateHookEnabled = false;
uint64_t VelocityForStateHookMovementSpeed = 0;
float VelocityForStateHook(PVOID This, PVOID State, PVOID Crouch)
{
    if (!VelocityForStateHookEnabled) return VelocityForState(This, State, Crouch);
    return VelocityForStateHookMovementSpeed;
}

/* globals */
Il2CppContext* context;
Il2CppWrapImage* GameAssemblyModule = {};
Il2CppWrapClass* FirstPersonMovementModule = {};
Il2CppWrapClass* PlayerMovementState = {};
Il2CppWrapClass* ReferenceHub = {};
Il2CppWrapClass* IMovementSpeedModifier = {};

namespace GameAssembly // Rt = Run Time
{
    void InitalizeGameAssembly(HMODULE GameAssembly)
    {
        PVOID VelocityForStateAddress = (PVOID)((uint64_t)GameAssembly + Offsets::VelocityForStateOffset());
        if (MH_CreateHook(VelocityForStateAddress, VelocityForStateHook, (void**)&VelocityForState) != MH_OK)
        {
            std::cout << "Hook init failed [1]" << std::endl;
            AlertDebugger("Hook init failed [1]");
            return;
        }

        if (MH_EnableHook(MH_ALL_HOOKS) != MH_OK)
        {
            std::cout << "GameAssembly hooks failed" << std::endl;
            AlertDebugger("GameAssembly hooks failed");
            return;
        }

        il2cpp_init Il2CppInit = (il2cpp_init)Functions::GetProcAddress(GameAssembly, "il2cpp_init");
        if (!Il2CppInit)
        {
            std::cout << "No init found" << std::endl;
            AlertDebugger("No init found");
            return;
        }
        Il2CppInit("IL2CPP Root Domain"); // this should be changed to a hook and we wait for the game to initalize as it seems thats more stable

        context = CreateIl2CppContext();
        while (!context->Attach()) continue;

        // initalization for il2cpp_sdk
        il2cpp_ctx = context;
        unityengine_core = context->GetImage(Il2CppWrap::hashStr("UnityEngine.CoreModule.dll"));

        GetPosition = (Il2CppFunction_t)((uint64_t)GameAssembly + Offsets::GetPositionOffset());
        GameAssemblyModule = context->GetImage(hashStr("Assembly-CSharp.dll"));
        FirstPersonMovementModule = GameAssemblyModule->GetClass(hashStr("PlayerRoles.FirstPersonControl"), hashStr("FirstPersonMovementModule"));
        PlayerMovementState = GameAssemblyModule->GetClass(hashStr("PlayerRoles.FirstPersonControl"), hashStr("PlayerMovementState"));
        IMovementSpeedModifier = GameAssemblyModule->GetClass(hashStr("PlayerRoles.FirstPersonControl"), hashStr("IMovementSpeedModifier"));
        ReferenceHub = GameAssemblyModule->GetClass(hashStr(""), hashStr("ReferenceHub"));
        if (!GameAssemblyModule || !FirstPersonMovementModule || !IMovementSpeedModifier || !PlayerMovementState || !ReferenceHub)
        {
            std::cout << "Some values were nullptr " << std::endl;
            AlertDebugger("Some values were nullptr");
            return;
        }
        std::cout << "Loaded (fixes crashing sometimes)" << std::endl;
	}

    /* test results
    * methods under an "Interface" have no pointer
    * trying to get position crashes
    */
    void TestFeature() // use this function for testing shit cause its already setup
    {
        Interface::Log("Nigger");
    }

    void SetWalkSpeed(float WalkSpeed)
    {
        Il2CppWrapProperty* LocalHub = ReferenceHub->GetProperty(hashStr("LocalHub"));
        if (!LocalHub) return;

        Il2CppObject* Class = LocalHub->GetValueAs<Il2CppObject*>(nullptr);
        if (!Class) return;

        Il2CppWrapField* WalkSpeedValue = FirstPersonMovementModule->GetField(hashStr("WalkSpeed"));
        if (!WalkSpeedValue) return;

        GameObject* PlayerObject = GameObject::GetFromComponent(Class);
        if (!PlayerObject)
        {
            Interface::Log("PlayerObject was nullptr");
            return;
        }

        // returns nullptr always for some reason
        Il2CppObject* MovementModuleInstance = PlayerObject->GetComponent(FirstPersonMovementModule);
        if (!MovementModuleInstance)
        {
            Interface::Log("MovementModule was nullptr");
            return;
        }

        WalkSpeedValue->SetValueImm(MovementModuleInstance, WalkSpeed);
        Interface::Log("Set WalkSpeed");
    }

    void SetMovementSpeed(bool Enabled, float MovementSpeed)
    {
        VelocityForStateHookEnabled = Enabled;
        VelocityForStateHookMovementSpeed = MovementSpeed;
    }

    void RenderEsp(ESP_SETTINGS EspSettings)
    {
        Interface::Log("Esp Render call");
    }

    void SetFreeCamState(bool Indicator)
    {
        Interface::Log("Free Cam request");
    }

    void SetFullBright(bool Indicator)
    {
        Interface::Log("Full bright request");
    }

    void SetSprintSpeed(float SprintSpeed)
    {
        Interface::Log("Set Sprint Speed");
    }

    void SetSneakSpeed(float SneakSpeed)
    {
        Interface::Log("Set Sneak Speed");
    }

    void SetCrouchSpeed(float CrouchSpeed)
    {
        Interface::Log("Set Crouch Speed");
    }

    void SetJumpSpeed(float JumpSpeed)
    {
        Interface::Log("Set Jump Speed (this might actually be JumpPower but misspelled idk)");
    }

    void AimbotScan(AIMING_AT Aiming, bool TeamKill)
    {
        Interface::Log("Aimbot scanning");
    }

    void TriggerBot(bool TeamKill)
    {
        Interface::Log("Triggerbot");
    }

    void SilentAimScan(AIMING_AT Aiming, bool TeamKill)
    {
        Interface::Log("Silent Aim Triggered");
    }
}