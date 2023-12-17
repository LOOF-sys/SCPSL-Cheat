#pragma once

class Component;
class Transform;
class GameObject : public Il2CppWrapObject {
public:
	static Il2CppWrapArray* FindObjectsOfType(Il2CppClass* klass, bool inactive = false);
	__forceinline static GameObject* GetFromComponent(Il2CppObject* obj) {
		return ((Component*)obj)->GetGameObject();
	}

	void DontDestroyOnLoad() {
		static Il2CppWrapMethod* ddol = nullptr;
		if (!ddol) {
			auto k = GetClass()->GetMethod(i2cHashStr("DontDestroyOnLoad"), 0);
			if (!k)
				return;

			ddol = k;
		}

		ddol->GetAs<void(__fastcall*)(GameObject*)>()(this);
	}

	Component* GetComponent(Il2CppClass* klass) {
		static Il2CppWrapMethod* gc = nullptr;
		if (!gc) {
			auto k = GetClass()->GetMethod(i2cHashStr("GetComponent"), 1);
			if (!k)
				return nullptr;

			gc = k;
		}

		auto k2 = (Il2CppWrapClass*)klass;
		return gc->GetAs<Component* (__fastcall*)(GameObject*, Il2CppObject*)>()(this, k2->GetTypeObject());
	}
	Il2CppWrapArray* GetComponents(Il2CppClass* klass, bool inactive = false) {
		static Il2CppWrapMethod* gc = nullptr;
		if (!gc) {
			auto k = GetClass()->GetMethod("GetComponentsInternal", 6);
			if (!k)
				return nullptr;

			gc = k;
		}

		auto k2 = (Il2CppWrapClass*)klass;
		typedef Il2CppWrapArray* (__fastcall* fGetComponents)(GameObject*, Il2CppObject*, bool staart, bool rec, bool include, bool rev, Il2CppObject*);
		return gc->GetAs<fGetComponents>()(this, k2->GetTypeObject(), false, true, inactive, false, nullptr);
	}
	Il2CppWrapArray* GetAllComponents(bool inactive = false) {
		static Il2CppWrapClass* k_comp = nullptr;
		if (!k_comp) {
			auto i = (Il2CppWrapImage*)GetClass()->image;
			if (!i)
				return nullptr;

			auto k = i->GetClass(i2cHashStr("UnityEngine"), i2cHashStr("Component"));
			if (!k)
				return nullptr;

			k_comp = k;
		}

		return GetComponents(k_comp, inactive);
	}

	Transform* GetTransform() {
		return GetPropValue<Transform*>(i2cHashStr("transform"));
	}

	bool GetActive() {
		return GetPropValue<bool>(i2cHashStr("activeSelf"));
	}
	void SetActive(bool v) {
		static Il2CppWrapMethod* sa = nullptr;
		if (!sa) {
			auto k = GetClass()->GetMethod(i2cHashStr("SetActive"), 1);
			if (!k)
				return;

			sa = k;
		}

		sa->GetAs<void(__fastcall*)(GameObject*, bool)>()(this, v);
	}

	Il2CppWrapString* ToString() {
		static Il2CppWrapMethod* ts = nullptr;
		if (!ts) {
			auto k = GetClass()->GetMethod(i2cHashStr("ToString"), 0);
			if (!k)
				return nullptr;

			ts = k;
		}

		return ts->GetAs<Il2CppWrapString* (__fastcall*)(GameObject*)>()(this);
	}
};