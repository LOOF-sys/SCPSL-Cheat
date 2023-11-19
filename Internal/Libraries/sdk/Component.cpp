#include "il2cpp_sdk.hpp"

static Il2CppWrapClass* k_comp = nullptr;
__forceinline Il2CppWrapClass* GetKComp() {
	if (k_comp)
		return k_comp;

	Il2CppWrapImage* coreMdl = GetUECoreMdl();
	if (!coreMdl)
		return nullptr;

	k_comp = coreMdl->GetClass(i2cHashStr("UnityEngine"), i2cHashStr("Component"));
	return k_comp;
}

GameObject* Component::GetGameObject() {
	static Il2CppWrapProperty* prop = nullptr;
	if (!prop) {
		Il2CppWrapClass* k = GetKComp();
		if (!k)
			return nullptr;

		auto p = k->GetProperty(i2cHashStr("gameObject"));
		if (!p)
			return nullptr;

		prop = p;
	}

	return prop->GetValueAs<GameObject*>(this);
}
Transform* Component::GetTransform() {
	static Il2CppWrapProperty* prop = nullptr;
	if (!prop) {
		Il2CppWrapClass* k = GetKComp();
		if (!k)
			return nullptr;

		auto p = k->GetProperty(i2cHashStr("transform"));
		if (!p)
			return nullptr;

		prop = p;
	}

	return prop->GetValueAs<Transform*>(this);
}