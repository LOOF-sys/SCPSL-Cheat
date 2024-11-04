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
			auto k = GetClass()->GetMethod(I2CHS("DontDestroyOnLoad"), Il2CppWrapMethodSig::CreateAsI64(0));
			if (!k)
				return;

			ddol = k;
		}

		//ddol->GetAs<void(__fastcall*)(GameObject*)>()(this);
	}

	Il2CppWrapArray* GetComponents(Il2CppClass* klass, bool inactive = false) {
		static Il2CppWrapMethod* gc = nullptr;
		if (!gc) {
			auto k = GetClass()->GetMethod("GetComponentsInternal", Il2CppWrapMethodSig::CreateAsI64(6));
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

			auto k = i->GetClass(I2CHS("UnityEngine"), I2CHS("Component"));
			if (!k)
				return nullptr;

			k_comp = k;
		}

		return GetComponents(k_comp, inactive);
	}
	template<typename T>
	T* GetComponent(Il2CppClass* klass, size_t index = 0) {
		Il2CppWrapArray* arr = GetComponents(klass, true);
		if (!arr || arr->max_len <= 0)
			return nullptr;
		if (arr->max_len <= index)
			return nullptr;

		if (arr->max_len == 1)
			index = 0;

		return (T*)arr->GetValue<Component*>(index, nullptr);
	}

	Transform* GetTransform() {
		return GetPropValue<Transform*>(I2CHS("transform"));
	}

	bool GetActive() {
		return GetPropValue<bool>(I2CHS("activeSelf"));
	}
	void SetActive(bool v) {
		static Il2CppWrapMethod* sa = nullptr;
		if (!sa) {
			auto k = GetClass()->GetMethod(I2CHS("SetActive"), Il2CppWrapMethodSig::CreateAsI64(1));
			if (!k)
				return;

			sa = k;
		}

		sa->GetAs<void(__fastcall*)(GameObject*, bool)>()(this, v);
	}

	Il2CppWrapString* ToString() {
		static Il2CppWrapMethod* ts = nullptr;
		if (!ts) {
			auto k = GetClass()->GetMethod(I2CHS("ToString"), Il2CppWrapMethodSig::CreateAsI64(0));
			if (!k)
				return nullptr;

			ts = k;
		}

		return ts->GetAs<Il2CppWrapString* (__fastcall*)(GameObject*)>()(this);
	}
};