#include "il2cpp_sdk.hpp"

Il2CppWrapImage* UECoreMdl = nullptr;
Il2CppWrapImage* GetUECoreMdl()
{
	if (UECoreMdl)
		return UECoreMdl;

	Il2CppContext* ctx = Il2CppContext::GetInstance();
	// No need to check if context is created cause which nigga wouldn't create a context

	UECoreMdl = ctx->GetImage(i2cHashStr("UnityEngine.CoreModule.dll"));
	return UECoreMdl;
}