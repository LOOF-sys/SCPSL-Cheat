#include "..\Source.hpp"
#include "..\Functions\Functions.hpp"
#include "minhook/MinHook.h"
#include "il2cppwrap/Source/Includes.hpp"
#include "il2cppwrap/Includes/IL2CppExports.h"
#include "il2cppwrap/Includes/IL2CppWrap.h"

#if (DEBUG_MODE)
#define AlertDebugger(Text) Functions::ThrowDebugException(Text, 0);
#define AlertDebuggerInDepth(Text, ExtraInfo) Functions::ThrowDebugException(Text, ExtraInfo)
#define DisplayDebugInfo(Text) Functions::DebugInformation(Text);
#else
#define AlertDebugger(Text) 
#define AlertDebuggerInDepth(Text, ExtraInfo)
#endif
using namespace Il2CppWrap;

/* globals */
Il2CppContext* context;
Il2CppWrapImage* GameAssemblyModule = {};
Il2CppWrapClass* FirstPersonMovementModule = {};
Il2CppWrapClass* PlayerMovementState = {};
Il2CppWrapClass* ReferenceHub = {};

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

        GameAssemblyModule = context->GetImage(hashStr("Assembly-CSharp.dll"));
        FirstPersonMovementModule = GameAssemblyModule->GetClass(hashStr("PlayerRoles.FirstPersonControl"), hashStr("FirstPersonMovementModule"));
        PlayerMovementState = GameAssemblyModule->GetClass(hashStr("PlayerRoles.FirstPersonControl"), hashStr("PlayerMovementState"));
        ReferenceHub = GameAssemblyModule->GetClass(hashStr(""), hashStr("ReferenceHub"));
        if (!GameAssemblyModule || !FirstPersonMovementModule || !PlayerMovementState || !ReferenceHub)
        {
            std::cout << "Some values were nullptr " << std::endl;
            AlertDebugger("Some values were nullptr");
            return;
        }
        std::cout << "Loaded (somehow this fixes retarded crashing)" << std::endl;
	}

    void SetSprinting(bool State)
    {
        Il2CppWrapProperty* LocalHub = ReferenceHub->GetProperty(hashStr("LocalHub"));
        if (!LocalHub) return;

        Il2CppObject* Class = LocalHub->GetValueAs<Il2CppObject*>(nullptr);
        if (!Class) return;

        Il2CppWrapField* Sprinting = PlayerMovementState->GetField(hashStr("Sprinting"));
        if (!Sprinting) return;

        // causes crash
        Sprinting->SetValueImm<bool>(Class, State);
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
        WalkSpeedValue->SetValueImm<float>(Class, WalkSpeed);
    }
}