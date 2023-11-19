#include "il2cpp_sdk.hpp"

static Il2CppWrapClass* k_obj = nullptr;
__forceinline Il2CppWrapClass* GetKObj() {
	if (k_obj)
		return k_obj;

	Il2CppWrapImage* coreMdl = GetUECoreMdl();
	if (!coreMdl)
		return nullptr;

	k_obj = coreMdl->GetClass(i2cHashStr("UnityEngine"), i2cHashStr("Object"));
	return k_obj;
}

Il2CppWrapArray* GameObject::FindObjectsOfType(Il2CppClass* klass, bool inactive) {
	static Il2CppWrapMethod* meth = nullptr;
	if (!meth) {
		Il2CppWrapClass* k = GetKObj();
		if (!k)
			return nullptr;

		auto m = k->GetMethod(i2cHashStr("FindObjectsOfType"), 2);
		if (!m)
			return nullptr;

		meth = m;
	}

	auto k2 = (Il2CppWrapClass*)klass;
	return meth->GetAs<Il2CppWrapArray* (__fastcall*)(Il2CppObject*, bool)>()(k2->GetTypeObject(), inactive);
}