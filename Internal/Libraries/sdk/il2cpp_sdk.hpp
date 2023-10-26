#pragma once

#if (!defined INCLUDED_INTO_MAIN)
#include "il2cppwrap/Source/Source.hpp"
#endif

Il2CppContext* __GetIl2CppContext();
Il2CppWrapImage* __GetUECoreModule();

struct Vector3 {
public:
	Vector3() {}
	Vector3(float x, float y) {
		this->x = x;
		this->y = y;
	}
	Vector3(float x, float y, float z) {
		this->x = x;
		this->y = y;
		this->z = z;
	}

public:
	float x = 0, y = 0, z = 0;
};

class GameObject;
class Transform : public Il2CppWrapObject {
public:
	Vector3* GetPosition() {
		return GetPropValue<Vector3*>(i2cHashStr("position"));
	}
	void SetPosition(Vector3 pos) {
		SetPropValue<Vector3>(i2cHashStr("position"), pos);
	}

	GameObject* GetGameObject() {
		return GetPropValue<GameObject*>(i2cHashStr("gameObject"));
	}
};

class Component;
class GameObject : public Il2CppWrapObject {
public:
	static Il2CppWrapArray* FindObjectsOfType(Il2CppClass* klass, bool inactive = false) {
		static Il2CppWrapMethod* foot = nullptr;
		if (!foot) {
			auto k = __GetUECoreModule()->GetClass(i2cHashStr("UnityEngine"), i2cHashStr("GameObject"));
			if (!k)
				return nullptr;

			auto m = k->GetMethod(i2cHashStr("FindObjectsOfType"), 2);
			if (!m)
				return nullptr;

			foot = m;
		}

		Il2CppWrapClass* klass2 = (Il2CppWrapClass*)klass;
		return foot->GetAs<Il2CppWrapArray* (__fastcall*)(Il2CppObject*, bool)>()(klass2->GetTypeObject(), inactive);
	}
	static GameObject* GetFromComponent(Il2CppObject* obj) {
		static Il2CppWrapProperty* go = nullptr;
		if (!go) {
			Il2CppWrapObject* wobj = (Il2CppWrapObject*)obj;
			auto k = wobj->GetClass();
			if (!k)
				return nullptr;

			auto p = k->GetProperty(i2cHashStr("gameObject"));
			if (!p)
				return nullptr;

			go = p;
		}

		return go->GetValueAs<GameObject*>(obj);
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

		Il2CppWrapClass* klass2 = (Il2CppWrapClass*)klass;
		return gc->GetAs<Component* (__fastcall*)(GameObject*, Il2CppObject*)>()(this, klass2->GetTypeObject());
	}
	Il2CppWrapArray* GetComponents(Il2CppClass* klass, bool inactive = false) {
		static Il2CppWrapMethod* gc = nullptr;
		if (!gc) {
			auto k = GetClass()->GetMethod(i2cHashStr("GetComponentsInternal"), 6);
			if (!k)
				return nullptr;

			gc = k;
		}

		Il2CppWrapClass* klass2 = (Il2CppWrapClass*)klass;
		typedef Il2CppWrapArray* (__fastcall* GetComponents_t)(GameObject*, Il2CppObject*, bool ustaart, bool recur, bool inactive, bool rev, Il2CppObject*);
		return gc->GetAs<GetComponents_t>()(this, klass2->GetTypeObject(), false, true, inactive, false, nullptr);
	}
	Il2CppWrapArray* GetAllComponents(bool inactive = false) {
		static Il2CppWrapClass* component = nullptr;
		if (!component) {
			auto i = (Il2CppWrapImage*)GetClass()->image;
			if (!i)
				return nullptr;

			auto k = i->GetClass(i2cHashStr("UnityEngine"), i2cHashStr("Component"));
			if (!k)
				return nullptr;

			component = k;
		}

		return GetComponents(component, inactive);
	}

	Transform* GetTransform() {
		return GetPropValue<Transform*>(i2cHashStr("transform"));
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

class Component : public Il2CppWrapObject {
public:
	GameObject* GetGameObject() {
		return GetPropValue<GameObject*>(i2cHashStr("gameObject"));
	}
	Transform* GetTransform() {
		return GetPropValue<Transform*>(i2cHashStr("transform"));
	}

	Il2CppWrapString* ToString() {
		static Il2CppWrapMethod* ts = nullptr;
		if (!ts) {
			auto k = GetClass()->GetMethod(i2cHashStr("ToString"), 0);
			if (!k)
				return nullptr;

			ts = k;
		}

		return ts->GetAs<Il2CppWrapString* (__fastcall*)(Component*)>()(this);
	}
};

class HashSet : public Il2CppWrapObject {
public:
	template<typename T>
	struct Slot {
		int hashCode;
		int next;
		T value;
	};

	template<typename T>
	T* GetValues(size_t* cnt) {
		if (!cnt)
			return nullptr;

		Il2CppWrapArray* arr = GetFieldValue<Il2CppWrapArray*>("_slots");
		int lastIdx = GetFieldValue<int>("_lastIndex");

		std::vector<Slot<T>> validSlots;
		for (int i = 0; i < lastIdx; i++) {
			Slot<T> slot = arr->GetValue<Slot<T>>(i, Slot<T>());
			if (slot.hashCode >= 0)
				validSlots.push_back(slot);
		}

		*cnt = validSlots.size();
		if (*cnt == 0)
			return nullptr;

		T* result = new T[*cnt];
		size_t cntr = 0;
		for (Slot<T> slot : validSlots)
			result[cntr++] = slot.value;

		return result;
	}
};