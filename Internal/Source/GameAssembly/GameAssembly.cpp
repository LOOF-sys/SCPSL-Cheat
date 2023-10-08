#include "..\Offsets\Offsets.hpp"
#include "..\Source.hpp"
#include "..\Functions\Functions.hpp"
#include "minhook/MinHook.h"
#include "il2cppwrap/Source/Includes.hpp"
#include "il2cppwrap/Includes/IL2CppStructs19_3.h"
#include "il2cppwrap/Includes/IL2CppExports.h"
#include "il2cppwrap/Includes/IL2CppWrap.h"
#include "..\Interface\Interface.hpp"

#if (DEBUG_MODE)
#define AlertDebugger(Text) Functions::ThrowDebugException(Text, 0);
#define AlertDebuggerInDepth(Text, ExtraInfo) Functions::ThrowDebugException(Text, ExtraInfo)
#define DisplayDebugInfo(Text) Functions::DebugInformation(Text);
#else
#define AlertDebugger(Text) 
#define AlertDebuggerInDepth(Text, ExtraInfo)
#endif
using namespace Il2CppWrap;

using Il2CppFunction_t = PVOID(*)(PVOID This);

Il2CppFunction_t GetPosition;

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

        GetPosition = (Il2CppFunction_t)((uint64_t)GameAssembly + Offsets::GetGetPositionOffset());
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
	}

    /* test results
    * methods under an "Interface" have no pointer
    */
    void TestFeature()
    {
        Il2CppWrapProperty* LocalHub = ReferenceHub->GetProperty(hashStr("LocalHub"));
        if (!LocalHub) return;

        Il2CppObject* Class = LocalHub->GetValueAs<Il2CppObject*>(nullptr);
        if (!Class) return;

        auto Vector3 = (Il2CppWrapClass*)GetPosition(Class);
        Il2CppWrapField* XField = Vector3->GetField("x");
        Il2CppWrapField* YField = Vector3->GetField("y");
        Il2CppWrapField* ZField = Vector3->GetField("z");

        double X = 0;
        double Y = 0;
        double Z = 0;

        XField->GetValue(Class, &X);
        YField->GetValue(Class, &Y);
        ZField->GetValue(Class, &Z);

        std::string Output = "X: " + std::to_string(X) + ", Y: " + std::to_string(Y) + ", Z: " + std::to_string(Z);
        Interface::Log(Output);
    }

    void SetSprinting(bool State)
    {
        Il2CppWrapProperty* LocalHub = ReferenceHub->GetProperty(hashStr("LocalHub"));
        if (!LocalHub) return;

        Il2CppObject* Class = LocalHub->GetValueAs<Il2CppObject*>(nullptr);
        if (!Class) return;

        Il2CppWrapField* Sprinting = PlayerMovementState->GetField(hashStr("Sprinting"));
        if (!Sprinting) return;

        bool SavedState = false;
        Sprinting->GetValue(Class, &SavedState);
        std::cout << SavedState << std::endl;
        Interface::Log(Functions::BoolToString(SavedState));
        //Sprinting->SetValueImm<bool>(Class, State);
    }

    void SetWalkSpeed(float WalkSpeed)
    {
        Il2CppWrapProperty* LocalHub = ReferenceHub->GetProperty(hashStr("LocalHub"));
        if (!LocalHub) return;

        Il2CppObject* Class = LocalHub->GetValueAs<Il2CppObject*>(nullptr);
        if (!Class) return;

        Il2CppWrapField* WalkSpeedValue = FirstPersonMovementModule->GetField(hashStr("WalkSpeed"));
        if (!WalkSpeedValue) return;

        // correctly sets walkspeed but scp only reads it once
        Interface::Log("WalkSpeed value set");
        WalkSpeedValue->SetValueImm<float>(Class, WalkSpeed);
    }
}