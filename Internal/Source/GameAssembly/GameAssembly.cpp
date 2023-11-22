#include "..\Offsets\Offsets.hpp"
#include "..\Source.hpp"
#include "..\Functions\Functions.hpp"
#include "minhook/MinHook.h"
#include "..\Interface\Interface.hpp"
#include "sdk/il2cpp_sdk.hpp"
#include "..\Interface\D2D\Color.hpp"

#if (DEBUG_MODE)
#define AlertDebugger(Text) Functions::ThrowDebugException(Text, 0);
#define AlertDebuggerInDepth(Text, ExtraInfo) Functions::ThrowDebugException(Text, ExtraInfo)
#define DisplayDebugInfo(Text) Functions::DebugInformation(Text);
#else
#define AlertDebugger(Text) 
#define AlertDebuggerInDepth(Text, ExtraInfo)
#endif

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

struct EspData
{
    bool updated; // This exists to mitigate memory leaks

    Il2CppWrapString* name;
    wchar_t* role;
    wchar_t* item;

    Color* color;

    Vector3 pos;
    Bounds bounds;
};

// typedefs
using Il2CppConstructor_t = void(*)(PVOID This);
using Il2CppFunction_t = PVOID(*)(PVOID This);
using VelocityForState_t = float(*)(PVOID This, PVOID State, PVOID Crouch);
using DealDamage_t = bool(*)(PVOID This, PVOID Unk1);
using NoclipIsPermitted_t = bool(*)(PVOID This, PVOID ReferenceHub);
using SetNoclipActive_t = void(*)(PVOID This, bool Active);
using TeslaGatePlayerInDamageRadius_t = bool(*)(PVOID This, PVOID GameObject);
using KillLocalPlayer_t = void(*)(PVOID This, PVOID Handler);
using GetAmbientLight_t = float(*)(Il2CppObject* This);
using RecoilHandler_t = void(*)(Il2CppObject* This, PVOID Settings, Il2CppObject* Weapon, float Recoil);
using CentralServerConstructor_t = void(*)(PVOID This);
using StaminaStatsConstructor_t = void(*)(Il2CppObject* This);
using ModifyStaminaValue_t = void(*)(Il2CppObject* This, float Value);
using GlobalBanUser_t = void(*)(PVOID This, PVOID Player, PVOID Sender);
using ServerProcessRaycastHit_t = void(*)(Il2CppObject* This, Il2CppObject* Ray, Il2CppObject* RaycastHit);
using FlashedConstructor_t = void(*)(PVOID This);
using DeafenedConstructor_t = void(*)(PVOID This);

// function pointers
Il2CppFunction_t GetPosition;
VelocityForState_t VelocityForState;
DealDamage_t DealDamage;
NoclipIsPermitted_t NoclipIsPermitted;
SetNoclipActive_t SetNoclipActive;
TeslaGatePlayerInDamageRadius_t TeslaGatePlayerInDamageRadius;
KillLocalPlayer_t KillLocalPlayer;
GetAmbientLight_t GetAmbientLight;
RecoilHandler_t RecoilHandler;
CentralServerConstructor_t CentralServerConstructor;
StaminaStatsConstructor_t StaminaStatsConstructor;
ModifyStaminaValue_t ModifyStaminaValue;
GlobalBanUser_t GlobalBanUser;
ServerProcessRaycastHit_t ServerProcessRaycastHit;
FlashedConstructor_t FlashedConstructor;
DeafenedConstructor_t DeafenedConstructor;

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

bool GetAmbientLightHookEnabled = false;
float GetAmbientLightHook(Il2CppObject* This)
{
    return (GetAmbientLightHookEnabled ? 1.f : GetAmbientLight(This));
}

uint64_t RecoilHandlerHookRecoilAmount = 0;
bool RecoilHandlerHookEnabled = false;
void RecoilHandlerHook(Il2CppObject* This, PVOID Settings, Il2CppObject* Weapon, float Recoil)
{
    if (!RecoilHandlerHookEnabled) return RecoilHandler(This, Settings, Weapon, Recoil);
    if (!RecoilHandlerHookRecoilAmount) return RecoilHandler(This, Settings, Weapon, 0);
    return RecoilHandler(This, Settings, Weapon, (Recoil / RecoilHandlerHookRecoilAmount));
}

uint64_t CentralServerConstructorHookCalls = 0;
bool CentralServerConstructorHookEnabled = true;
void CentralServerConstructorHook(PVOID This)
{
    if (!CentralServerConstructorHookEnabled) return CentralServerConstructor(This);
    if (CentralServerConstructorHookCalls > 1000) CentralServerConstructorHookEnabled = false; // since theres a million thread running we just do a bool + the compile time errors go wild
    ++CentralServerConstructorHookCalls;
}

Il2CppObject* LocalStaminaStats = {};
void StaminaStatsConstructorHook(Il2CppObject* This)
{
    StaminaStatsConstructor(This);
    LocalStaminaStats = This;
}

void GlobalBanUserHook(PVOID This, PVOID Player, PVOID Sender)
{
    return;
}

bool ServerProcessRaycastHitHookEnabled = false;
void ServerProcessRaycastHitHook(Il2CppObject* This, Il2CppObject* Ray, Il2CppObject* RaycastHit)
{
    if (!ServerProcessRaycastHitHookEnabled) return ServerProcessRaycastHit(This, Ray, RaycastHit);
    return ServerProcessRaycastHit(This, Ray, RaycastHit);
}

void FlashedConstructorHook(PVOID This) // disable flashbangs
{
    return;
}

void DeafenedConstructorHook(PVOID This) // disable grenade deafening
{
    return;
}

/* globals */
Il2CppContext* context;
Il2CppWrapImage* GameAssemblyModule = {};
Il2CppWrapClass* FirstPersonMovementModule = {};
Il2CppWrapClass* PlayerMovementState = {};
Il2CppWrapClass* GReferenceHub = {}; // renamed to avoid conflict
Il2CppWrapClass* IMovementSpeedModifier = {};
Il2CppWrapClass* PlayerStats = {};
Il2CppWrapClass* FpcNoclip = {};
Il2CppWrapClass* TeslaGate = {};
Il2CppWrapClass* StandardRoleBase = {};
Il2CppWrapClass* RecoilShake = {};
Il2CppWrapClass* CentralServer = {};
Il2CppWrapClass* StaminaStat = {};
Il2CppWrapClass* BanPlayer = {};
Il2CppWrapClass* Flashed = {};
Il2CppWrapClass* Deafened = {};
std::map<ETeam, Color*> TeamColors = {};
CustomRenderTarget* RenderTarget = {};
Color32* DefaultColor = {};
bool TeamColorsLoaded = false;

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
        std::cout << "il2cpp initing..." << std::endl;
        Il2CppInit("IL2CPP Root Domain"); // this should be changed to a hook and we wait for the game to initalize as it seems thats more stable
        std::cout << "il2cpp initalized" << std::endl;

        context = context->CreateContext();
        while (!context->Attach()) continue;
        std::cout << "attached" << std::endl;

        // il2cpp sdk init
        RFSetIl2CppContext(context);
        CMSetIl2CppContext(context);
        RDSetIl2CppContext(context);
        NWSetIl2CppContext(context);
        PRSetIl2CppContext(context);

        GameAssemblyModule = context->GetImage(i2cHashStr("Assembly-CSharp.dll"));
        FirstPersonMovementModule = GameAssemblyModule->GetClass(i2cHashStr("PlayerRoles.FirstPersonControl"), i2cHashStr("FirstPersonMovementModule"));
        PlayerMovementState = GameAssemblyModule->GetClass(i2cHashStr("PlayerRoles.FirstPersonControl"), i2cHashStr("PlayerMovementState"));
        IMovementSpeedModifier = GameAssemblyModule->GetClass(i2cHashStr("PlayerRoles.FirstPersonControl"), i2cHashStr("IMovementSpeedModifier"));
        GReferenceHub = GameAssemblyModule->GetClass(i2cHashStr(""), i2cHashStr("ReferenceHub"));
        PlayerStats = GameAssemblyModule->GetClass(i2cHashStr("PlayerStatsSystem"), i2cHashStr("PlayerStats"));
        FpcNoclip = GameAssemblyModule->GetClass(i2cHashStr("PlayerRoles.FirstPersonControl"), i2cHashStr("FpcNoclip"));
        TeslaGate = GameAssemblyModule->GetClass(i2cHashStr(""), i2cHashStr("TeslaGate"));
        StandardRoleBase = GameAssemblyModule->GetClass(i2cHashStr("PlayerRoles.FirstPersonControl"), i2cHashStr("FpcStandardRoleBase"));
        RecoilShake = GameAssemblyModule->GetClass(i2cHashStr("CameraShaking"), i2cHashStr("RecoilShake"));
        CentralServer = GameAssemblyModule->GetClass(i2cHashStr(""), i2cHashStr("CentralServer"));
        StaminaStat = GameAssemblyModule->GetClass(i2cHashStr("PlayerStatsSystem"), i2cHashStr("StaminaStat"));
        BanPlayer = GameAssemblyModule->GetClass(i2cHashStr(""), i2cHashStr("BanPlayer"));
        Flashed = GameAssemblyModule->GetClass(i2cHashStr("CustomPlayerEffects"), i2cHashStr("Flashed"));
        Deafened = GameAssemblyModule->GetClass(i2cHashStr("CustomPlayerEffects"), i2cHashStr("Deafened"));
        if (!GameAssemblyModule || !FirstPersonMovementModule || !PlayerMovementState || !IMovementSpeedModifier || !GReferenceHub || !PlayerStats || !FpcNoclip || !TeslaGate || !StandardRoleBase || !RecoilShake || !StaminaStat || !BanPlayer || !Flashed || !Deafened)
        {
            std::cout << "FATAL ERROR, CORE CLASS COULD NOT BE LOCATED, LOGS:" << std::endl;
            std::cout << GameAssemblyModule << "\n" << FirstPersonMovementModule << "\n" << PlayerMovementState << "\n" << IMovementSpeedModifier << "\n" << GReferenceHub << "\n" << PlayerStats << "\n" << FpcNoclip << "\n" << TeslaGate << "\n" << StandardRoleBase << "\n" << RecoilShake << "\n" << StaminaStat << "\n" << BanPlayer << "\n" << Flashed << "\n" << Deafened << std::endl;
            return;
        }
        ModifyStaminaValue = (ModifyStaminaValue_t)StaminaStat->GetMethod(i2cHashStr("ModifyAmount"), 1)->methodPtr;

        PVOID VelocityForStateAddress = FirstPersonMovementModule->GetMethod("VelocityForState", 2)->methodPtr;
        PVOID DealDamageAddress = PlayerStats->GetMethod("DealDamage", 1)->methodPtr;
        PVOID KillLocalPlayerAddress = PlayerStats->GetMethod("KillPlayer", 1)->methodPtr;
        PVOID TeslaGatePlayerInDamageRadiusAddress = TeslaGate->GetMethod("PlayerInHurtRange", 1)->methodPtr;
        PVOID RecoilHandlerAddress = RecoilShake->GetMethod(i2cHashStr(".ctor"), 3)->methodPtr;
        PVOID CentralServerConstructorAddress = CentralServer->GetMethod(i2cHashStr(".ctor"), 0)->methodPtr;
        PVOID StaminaStatsConstructorAddress = StaminaStat->GetMethod(i2cHashStr(".ctor"), 0)->methodPtr;
        PVOID GlobalBanUserAddress = BanPlayer->GetMethod(i2cHashStr("GlobalBanUser"), 2)->methodPtr;
        PVOID FlashedConstructorAddress = Flashed->GetMethod(i2cHashStr(".ctor"), 0)->methodPtr;
        //PVOID DeafenedConstructorAddress = Deafened->GetMethod(i2cHashStr(".ctor"), 0)->methodPtr;
        if (!Functions::CreateHook(VelocityForStateAddress, VelocityForStateHook, (void**)&VelocityForState)) return;
        if (!Functions::CreateHook(DealDamageAddress, DealDamageHook, (void**)&DealDamage)) return;
        if (!Functions::CreateHook(TeslaGatePlayerInDamageRadiusAddress, TeslaGatePlayerInDamageRadiusHook, (void**)&TeslaGatePlayerInDamageRadius)) return;
        if (!Functions::CreateHook(KillLocalPlayerAddress, KillLocalPlayerHook, (void**)&KillLocalPlayer)) return;
        if (!Functions::CreateHook(RecoilHandlerAddress, RecoilHandlerHook, (void**)&RecoilHandler)) return;
        if (!Functions::CreateHook(CentralServerConstructorAddress, CentralServerConstructorHook, (void**)&CentralServerConstructor)) return;
        if (!Functions::CreateHook(StaminaStatsConstructorAddress, StaminaStatsConstructorHook, (void**)&StaminaStatsConstructor)) return;
        if (!Functions::CreateHook(GlobalBanUserAddress, GlobalBanUserHook, (void**)&GlobalBanUser)) return;
        if (!Functions::CreateHook(FlashedConstructorAddress, FlashedConstructorHook, (void**)&FlashedConstructor)) return;
        //if (!Functions::CreateHook(DeafenedConstructorAddress, DeafenedConstructorHook, (void**)&DeafenedConstructor)) return; somehow this crashes
        if (!Functions::EnableHooks()) return;
        std::cout << "Loaded (fixes crashing sometimes)" << std::endl;
        while (CentralServerConstructorHookEnabled) continue; // wait for the hook to be called to know that il2cpp has been fully loaded
	}

    void InitalizeLateHooks()
    {
        // hook lighting handlers
        Il2CppWrapProperty* AmbientLightProperty = StandardRoleBase->GetProperty(i2cHashStr("AmbientLight"));
        while (!AmbientLightProperty) AmbientLightProperty = StandardRoleBase->GetProperty(i2cHashStr("AmbientLight"));
        if (!Functions::CreateHookAndEnable(AmbientLightProperty->get->methodPtr, GetAmbientLightHook, (void**)&GetAmbientLight)) return;

        Interface::Log("Features Initalized");
    }

    /* test results
    * methods under an "Interface" have no pointer
    * trying to get position crashes
    */
    void TestFeature() // use this function for testing shit cause its already setup
    {

    }

    void SetInfiniteStamina(bool Enabled)
    {
        if (!Enabled || !LocalStaminaStats) return;
        MEMORY_BASIC_INFORMATION AddressInfo = {};
        if (!VirtualQuery(LocalStaminaStats, &AddressInfo, sizeof(AddressInfo))) return;
        if (AddressInfo.State == MEM_FREE || AddressInfo.Protect == PAGE_READONLY) return;
        ModifyStaminaValue(LocalStaminaStats, 1);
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

    void RenderEsp(IDXGISwapChain* SwapChain, ESP_SETTINGS EspSettings)
    {
        if (!TeamColorsLoaded)
        {
            TeamColors[ETeam_SCP] = new Color32(220, 0, 0);
            TeamColors[ETeam_FoundationForces] = new Color32(20, 80, 220);
            TeamColors[ETeam_ChaosInsurgency] = new Color32(0, 120, 30);
            TeamColors[ETeam_Scientists] = new Color32(220, 190, 60);
            TeamColors[ETeam_ClassD] = new Color32(230, 110, 20);
            TeamColors[ETeam_Dead] = new Color32(100, 100, 100);
            TeamColors[ETeam_OtherAlive] = new Color32(210, 20, 190);
            DefaultColor = new Color32(255, 0, 0);
            TeamColorsLoaded = true;
        }

        if (!RenderTarget)
        {
            IDXGISurface* Surface = {};
            if (FAILED(SwapChain->GetBuffer(0, IID_PPV_ARGS(&Surface))))
            {
                Interface::Log("RenderTarget failed to load");
                return;
            }
            
            if (FAILED(CreateFactoryAndRenderTarget(Surface)))
            {
                Interface::Log("RenderTarget failed to create");
                return;
            }
            RenderTarget = D2DUtils::GetRenderTarget();
        }
        RenderTarget->UpdateCamera();
        RenderTarget->BeginDraw();
        RenderTarget->SetTransform(D2D1::Matrix3x2F::Identity());

        Camera* CurrentCamera = RenderTarget->GetCamera();
        IDWriteTextFormat* NameTextFormat = nullptr;
        if (!RenderTarget->CreateFormat(L"Verdana", 12, &NameTextFormat))
        {
            Interface::Log("Failed to create format");
            return;
        }

        HashSet* AllHubs = ReferenceHub::GetAllHubs();
        uint64_t Count = 0;
        ReferenceHub** Hubs = AllHubs->GetValues<ReferenceHub*>(&Count);
        ReferenceHub* LocalHub = ReferenceHub::GetLocalHub();

        // render esp per player
        for (uint64_t i = 0; i < Count; i++)
        {
            ReferenceHub* CurrentHub = Hubs[i];
            if (CurrentHub == LocalHub || !CurrentHub->IsAlive()) continue;
            if (CurrentHub->GetTeam() == LocalHub->GetTeam() && !EspSettings.TeamEsp) continue;

            EspData EspProfile = {};
            NicknameSync* Nickname = CurrentHub->GetNicknameSync();
            EspProfile.name = Nickname->GetDisplayName();
            EspProfile.color = TeamColors[CurrentHub->GetTeam()];
            EspProfile.pos = CurrentHub->GetTransform()->GetPosition() + Vector3(0, 1, 0);

            Vector3 LocalPosition = LocalHub->GetTransform()->GetPosition() + Vector3(0, 1, 0);
            Vector3 DistanceVector = (LocalPosition - EspProfile.pos);
            double Distance = sqrt((DistanceVector.x * DistanceVector.x) + (DistanceVector.y * DistanceVector.y) + (DistanceVector.z * DistanceVector.z));

            Vector3 ScreenPosition = CurrentCamera->W2S(EspProfile.pos);
            if (ScreenPosition.z < 0) continue;

            D2D1_SIZE_F Size = RenderTarget->GetSize();
            ScreenPosition.y = Size.height - ScreenPosition.y;

            Il2CppWrapString* PlayerName = EspProfile.name;
            D2D1_RECT_F NameBox = D2D1::RectF(ScreenPosition.x, ScreenPosition.y, ScreenPosition.x + 100, ScreenPosition.y + 14); // these parameters determine the position, not the size

            Color* TeamColor = EspProfile.color;
            if (!TeamColor) TeamColor = DefaultColor;

            std::wstring FullDisplay = PlayerName->GetString();
            FullDisplay = FullDisplay + L"\n" + std::to_wstring((uint64_t)Distance) + L"m";
            RenderTarget->DrawTextA(FullDisplay.c_str(), FullDisplay.size(), NameTextFormat, &NameBox, TeamColor->GetBrush(RenderTarget));
        }

        if (RenderTarget->EndDraw() == D2DERR_RECREATE_TARGET)
        {
            RenderTarget->Release();
            RenderTarget = nullptr;
        }
    }

    void ChangeRecoil(bool State, uint64_t RecoilDivisor)
    {
        RecoilHandlerHookEnabled = State;
        RecoilHandlerHookRecoilAmount = RecoilDivisor;
        Interface::Log("Recoil set");
    }

    void SetFreeCamState(bool Indicator)
    {
        Interface::Log("Free Cam request");
    }

    void SetFullBright(bool Indicator)
    {
        GetAmbientLightHookEnabled = Indicator;
        Interface::Log("Full bright set");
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