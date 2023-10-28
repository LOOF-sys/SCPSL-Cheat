#include "..\Offsets\Offsets.hpp"
#include "..\Source.hpp"
#include "..\Functions\Functions.hpp"
#include "minhook/MinHook.h"
#include "il2cppwrap/Source/Source.hpp"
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

// compatability
Il2CppContext* il2cpp_ctx;
Il2CppWrapImage* UE_CoreModule;
Il2CppContext* __GetIl2CppContext()
{
    return il2cpp_ctx;
}
Il2CppWrapImage* __GetUECoreModule()
{
    return UE_CoreModule;
}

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
using VelocityForState_t = float(*)(PVOID This, PVOID State, PVOID Crouch);
using DealDamage_t = bool(*)(PVOID This, PVOID Unk1);
using NoclipIsPermitted_t = bool(*)(PVOID This, PVOID ReferenceHub);
using SetNoclipActive_t = void(*)(PVOID This, bool Active);
using TeslaGatePlayerInDamageRadius_t = bool(*)(PVOID This, PVOID GameObject);
using KillLocalPlayer_t = void(*)(PVOID This, PVOID Handler);

// function pointers
Il2CppFunction_t GetPosition;
VelocityForState_t VelocityForState;
DealDamage_t DealDamage;
NoclipIsPermitted_t NoclipIsPermitted;
SetNoclipActive_t SetNoclipActive;
TeslaGatePlayerInDamageRadius_t TeslaGatePlayerInDamageRadius;
KillLocalPlayer_t KillLocalPlayer;

/* (for clang dumbassism sake, rename all variables linked to a hook the name of the function + the variable name) */
bool VelocityForStateHookEnabled = false;
uint64_t VelocityForStateHookMovementSpeed = 0;
float VelocityForStateHook(PVOID This, PVOID State, PVOID Crouch)
{
    if (!VelocityForStateHookEnabled) return VelocityForState(This, State, Crouch);
    return VelocityForStateHookMovementSpeed;
}

bool DealDamageHookEnabled = false;
bool DealDamageHook(PVOID This, PVOID Unk1)
{
    if (!DealDamageHookEnabled) return DealDamage(This, Unk1);
    return true;
}

bool NoclipIsPermittedHookEnabled = false;
bool NoclipIsPermittedHook(PVOID This, PVOID ReferenceHub)
{
    if (!NoclipIsPermittedHookEnabled) return NoclipIsPermitted(This, ReferenceHub);
    return true;
}

bool TeslaGatePlayerInDamageRadiusHookEnabled = false;
bool TeslaGatePlayerInDamageRadiusHook(PVOID This, PVOID GameObject)
{
    if (!TeslaGatePlayerInDamageRadiusHookEnabled) return TeslaGatePlayerInDamageRadius(This, GameObject);
    return false;
}

bool KillLocalPlayerHookEnabled = false;
void KillLocalPlayerHook(PVOID This, PVOID Handler)
{
    if (!KillLocalPlayerHookEnabled) return KillLocalPlayer(This, Handler);
    return;
}

/* globals */
Il2CppContext* context;
Il2CppWrapImage* GameAssemblyModule = {};
Il2CppWrapClass* FirstPersonMovementModule = {};
Il2CppWrapClass* PlayerMovementState = {};
Il2CppWrapClass* ReferenceHub = {};
Il2CppWrapClass* IMovementSpeedModifier = {};
Il2CppWrapClass* PlayerStats = {};
Il2CppWrapClass* FpcNoclip = {};
Il2CppWrapClass* TeslaGate = {};

namespace GameAssembly // Rt = Run Time
{
    void InitalizeGameAssembly(HMODULE GameAssembly)
    {
        il2cpp_init Il2CppInit = (il2cpp_init)Functions::GetProcAddress(GameAssembly, "il2cpp_init");
        if (!Il2CppInit)
        {
            std::cout << "No init found" << std::endl;
            AlertDebugger("No init found");
            return;
        }
        Il2CppInit("IL2CPP Root Domain"); // this should be changed to a hook and we wait for the game to initalize as it seems thats more stable

        context = context->CreateContext();
        while (!context->Attach()) continue;

        // il2cpp sdk init
        il2cpp_ctx = context;
        UE_CoreModule = context->GetImage(i2cHashStr("UnityEngine.CoreModule.dll"));

        GameAssemblyModule = context->GetImage(i2cHashStr("Assembly-CSharp.dll"));
        FirstPersonMovementModule = GameAssemblyModule->GetClass(i2cHashStr("PlayerRoles.FirstPersonControl"), i2cHashStr("FirstPersonMovementModule"));
        PlayerMovementState = GameAssemblyModule->GetClass(i2cHashStr("PlayerRoles.FirstPersonControl"), i2cHashStr("PlayerMovementState"));
        IMovementSpeedModifier = GameAssemblyModule->GetClass(i2cHashStr("PlayerRoles.FirstPersonControl"), i2cHashStr("IMovementSpeedModifier"));
        ReferenceHub = GameAssemblyModule->GetClass(i2cHashStr(""), i2cHashStr("ReferenceHub"));
        PlayerStats = GameAssemblyModule->GetClass(i2cHashStr("PlayerStatsSystem"), i2cHashStr("PlayerStats"));
        FpcNoclip = GameAssemblyModule->GetClass(i2cHashStr("PlayerRoles.FirstPersonControl"), i2cHashStr("FpcNoclip"));
        TeslaGate = GameAssemblyModule->GetClass(i2cHashStr(""), i2cHashStr("TeslaGate"));

        PVOID VelocityForStateAddress = FirstPersonMovementModule->GetMethod("VelocityForState", 2)->methodPtr;
        PVOID DealDamageAddress = PlayerStats->GetMethod("DealDamage", 1)->methodPtr;
        PVOID KillLocalPlayerAddress = PlayerStats->GetMethod("KillPlayer", 1)->methodPtr;
        PVOID TeslaGatePlayerInDamageRadiusAddress = TeslaGate->GetMethod("PlayerInHurtRange", 1)->methodPtr;
        if (!Functions::CreateHook(VelocityForStateAddress, VelocityForStateHook, (void**)&VelocityForState)) return;
        if (!Functions::CreateHook(DealDamageAddress, DealDamageHook, (void**)&DealDamage)) return;
        if (!Functions::CreateHook(TeslaGatePlayerInDamageRadiusAddress, TeslaGatePlayerInDamageRadiusHook, (void**)&TeslaGatePlayerInDamageRadius)) return;
        if (!Functions::CreateHook(KillLocalPlayerAddress, KillLocalPlayerHook, (void**)&KillLocalPlayer)) return;
        if (!Functions::EnableHooks()) return;
        std::cout << "Loaded (fixes crashing sometimes)" << std::endl;
	}

    /* test results
    * methods under an "Interface" have no pointer
    * trying to get position crashes
    */
    void TestFeature() // use this function for testing shit cause its already setup
    {
        Il2CppWrapField* LocalPlayerStats = ReferenceHub->GetField("playerStats");
        if (!LocalPlayerStats)
        {
            Interface::Log("No player stats");
            return;
        }

        Il2CppWrapField* AllHubs = (Il2CppWrapField*)((Il2CppFunction_t)ReferenceHub->GetMethod("get_AllHubs", 0)->methodPtr)(ReferenceHub);
        if (!AllHubs)
        {
            Interface::Log("No hubs found");
            return;
        }

        HashSet* Hashes = AllHubs->GetValueAs<HashSet*>(nullptr);
        if (!Hashes)
        {
            Interface::Log("No hashes found");
        }

        uint64_t Size = 0;
        Il2CppWrapObject** Values = Hashes->GetValues<Il2CppWrapObject*>(&Size);
        std::cout << Values << " " << Size << std::endl;
        /*
        uint64_t PointerToPlayerStats = 0;
        LocalPlayerStats->GetValue(Values[0], &PointerToPlayerStats);
        std::cout << (PVOID)PointerToPlayerStats << std::endl;
        */
    }

    void SetInfiniteStamina(bool Enabled)
    {
        return;
    }

    void SetNoclipState(bool State)
    {
        NoclipIsPermittedHookEnabled = State;
        return; // disabled actual noclip because no class
        return SetNoclipActive(nullptr, State);
    }

    void SetMovementSpeed(bool Enabled, float MovementSpeed)
    {
        VelocityForStateHookEnabled = Enabled;
        VelocityForStateHookMovementSpeed = MovementSpeed;
    }
    
    void SetClientGodmode(bool State)
    {
        TeslaGatePlayerInDamageRadiusHookEnabled = State;
        KillLocalPlayerHookEnabled = State;
        DealDamageHookEnabled = State;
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