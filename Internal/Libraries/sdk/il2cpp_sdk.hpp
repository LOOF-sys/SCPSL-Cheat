#pragma once

#if (!defined INCLUDED_INTO_MAIN)
#include "il2cppwrap/Source/Includes.hpp"
#include "il2cppwrap/Includes/IL2CppStructs19_3.h"
#include "il2cppwrap/Includes/IL2CppExports.h"
#include "il2cppwrap/Includes/IL2CppWrap.h"
#endif

using namespace Il2CppWrap;
Il2CppWrapImage* unityengine_core;
Il2CppContext* il2cpp_ctx;

class Vector3 : public Il2CppObject {
public:
	float GetX() {
		static Il2CppWrapClass* v3 = unityengine_core->GetClass(hashStr("UnityEngine"), hashStr("Vector3"));
		static Il2CppWrapField* x_fld = v3->GetField(hashStr("x"));

		return x_fld->GetValueAs<float>(this);
	}
	float GetY() {
		static Il2CppWrapClass* v3 = unityengine_core->GetClass(hashStr("UnityEngine"), hashStr("Vector3"));
		static Il2CppWrapField* y_fld = v3->GetField(hashStr("y"));

		return y_fld->GetValueAs<float>(this);
	}
	float GetZ() {
		static Il2CppWrapClass* v3 = unityengine_core->GetClass(hashStr("UnityEngine"), hashStr("Vector3"));
		static Il2CppWrapField* z_fld = v3->GetField(hashStr("z"));

		return z_fld->GetValueAs<float>(this);
	}

	void SetX(float x) {
		static Il2CppWrapClass* v3 = unityengine_core->GetClass(hashStr("UnityEngine"), hashStr("Vector3"));
		static Il2CppWrapField* x_fld = v3->GetField(hashStr("x"));

		x_fld->SetValueImm<float>(this, x);
	}
	void SetY(float y) {
		static Il2CppWrapClass* v3 = unityengine_core->GetClass(hashStr("UnityEngine"), hashStr("Vector3"));
		static Il2CppWrapField* y_fld = v3->GetField(hashStr("y"));

		y_fld->SetValueImm<float>(this, y);
	}
	void SetZ(float z) {
		static Il2CppWrapClass* v3 = unityengine_core->GetClass(hashStr("UnityEngine"), hashStr("Vector3"));
		static Il2CppWrapField* z_fld = v3->GetField(hashStr("z"));

		z_fld->SetValueImm<float>(this, z);
	}
};

class GameObject;
class Transform : public Il2CppObject {
public:
	Vector3* GetPosition() {
		static Il2CppWrapClass* tr = unityengine_core->GetClass(hashStr("UnityEngine"), hashStr("Transform"));
		static Il2CppWrapProperty* pos = tr->GetProperty(hashStr("position"));

		return pos->GetValueAs<Vector3*>(this);
	}
	void SetPosition(Vector3* vec) {
		static Il2CppWrapClass* tr = unityengine_core->GetClass(hashStr("UnityEngine"), hashStr("Transform"));
		static Il2CppWrapProperty* pos = tr->GetProperty(hashStr("position"));

		pos->SetValueImm<Vector3*>(this, vec);
	}

	GameObject* GetGameObject() {
		static Il2CppWrapClass* tr = unityengine_core->GetClass(hashStr("UnityEngine"), hashStr("Transform"));
		static Il2CppWrapProperty* go = tr->GetProperty(hashStr("gameObject"));

		return go->GetValueAs<GameObject*>(this);
	}
};

class Component : public Il2CppObject {
public:
	GameObject* GetGameObject() {
		static auto comp = unityengine_core->GetClass(hashStr("UnityEngine"), hashStr("Component"));
		static auto ggo = comp->GetMethod(hashStr("get_gameObject"));

		typedef GameObject* (__fastcall* GGOFunc)(Component* __this);
		return ggo->GetPointerAs<GGOFunc>()(this);
	}
	Transform* GetTransform() {
		static auto comp = unityengine_core->GetClass(hashStr("UnityEngine"), hashStr("Component"));
		static auto gt = comp->GetMethod(hashStr("get_transform"));

		typedef Transform* (__fastcall* GTFunc)(Component* __this);
		return gt->GetPointerAs<GTFunc>()(this);
	}

	Il2CppString* ToString() {
		static Il2CppWrapClass* goc = unityengine_core->GetClass(Il2CppWrap::hashStr("UnityEngine"), Il2CppWrap::hashStr("Component"));
		static Il2CppWrapMethod* ts = goc->GetMethod("ToString", 0);

		typedef Il2CppString* (__fastcall* TSFunc)(Component* __this);
		return ts->GetPointerAs<TSFunc>()(this);
	}
};

class GameObject : public Il2CppObject {
public:
	void DontDestroyOnLoad() {
		static Il2CppWrapClass* goc = unityengine_core->GetClass(hashStr("UnityEngine"), hashStr("GameObject"));
		static Il2CppWrapMethod* ddol = goc->GetMethod(hashStr("DontDestroyOnLoad"));

		typedef void(__fastcall* DDOLFunc)(GameObject*);
		ddol->GetPointerAs<DDOLFunc>()(this);
	}

	Component* GetComponent(Il2CppWrapClass* klass) {
		static auto getObj = il2cpp_ctx->GetExport<il2cpp_type_get_object>("il2cpp_type_get_object");

		static Il2CppWrapClass* goc = unityengine_core->GetClass(hashStr("UnityEngine"), hashStr("GameObject"));
		static Il2CppWrapMethod* gc = goc->GetMethod("GetComponent", 1);

		typedef Component* (__fastcall* GCFunc)(GameObject* __this, Il2CppObject* type);
		return gc->GetPointerAs<GCFunc>()(this, getObj(klass->GetType()));
	}
	Component* GetComponent(Il2CppClass* klass) {
		Il2CppWrapClass* wrapped = new Il2CppWrapClass(klass);
		if (!wrapped->Inited())
			wrapped->Init();

		Component* res = GetComponent(wrapped);
		wrapped->Clear();
		delete wrapped;

		return res;
	}

	Il2CppArray* GetComponents(Il2CppWrapClass* klass, bool inactive = false) {
		static auto getObj = il2cpp_ctx->GetExport<il2cpp_type_get_object>("il2cpp_type_get_object");

		static Il2CppWrapClass* goc = unityengine_core->GetClass(hashStr("UnityEngine"), hashStr("GameObject"));
		static Il2CppWrapMethod* gc = goc->GetMethod(hashStr("GetComponentsInternal"));

		typedef Il2CppArray* (__fastcall* GCFunc)(GameObject* __this, Il2CppObject* type, bool ustaart, bool recur, bool incInactive, bool rev, Il2CppObject* retList);
		return gc->GetPointerAs<GCFunc>()(this, getObj(klass->GetType()), false, true, inactive, false, nullptr);
	}
	Il2CppArray* GetComponents(Il2CppClass* klass, bool inactive = false) {
		Il2CppWrapClass* wrapped = new Il2CppWrapClass(klass);
		if (!wrapped->Inited())
			wrapped->Init();

		Il2CppArray* res = GetComponents(wrapped, inactive);
		wrapped->Clear();
		delete wrapped;

		return res;
	}

	Il2CppArray* GetAllComponents(bool inactive = false) {
		static auto comp = unityengine_core->GetClass(hashStr("UnityEngine"), hashStr("Component"));
		return GetComponents(comp, inactive);
	}

	Transform* GetTransform() {
		static Il2CppWrapClass* goc = unityengine_core->GetClass(hashStr("UnityEngine"), hashStr("GameObject"));
		static Il2CppWrapProperty* tr = goc->GetProperty(hashStr("transform"));

		return tr->GetValueAs<Transform*>(this);
	}

	static Il2CppArray* FindObjectsOfType(Il2CppWrapClass* klass, bool inactive = false) {
		static auto getObj = il2cpp_ctx->GetExport<il2cpp_type_get_object>("il2cpp_type_get_object");

		static Il2CppWrapClass* goc = unityengine_core->GetClass(hashStr("UnityEngine"), hashStr("GameObject"));
		static Il2CppWrapMethod* foot = goc->GetMethod("FindObjectsOfType", 2);

		typedef Il2CppArray* (__fastcall* FOOTFunc)(Il2CppObject* type, bool inactive);
		return foot->GetPointerAs<FOOTFunc>()(getObj(klass->GetType()), inactive);
	}
	static Il2CppArray* FindObjectsOfType(Il2CppClass* klass, bool inactive = false) {
		Il2CppWrapClass* wrapped = new Il2CppWrapClass(klass);
		if (!wrapped->Inited())
			wrapped->Init();

		Il2CppArray* res = FindObjectsOfType(wrapped, inactive);
		wrapped->Clear();
		delete wrapped;

		return res;
	}

	static GameObject* GetFromComponent(Il2CppObject* c) {
		static Il2CppWrapClass* comp = unityengine_core->GetClass(hashStr("UnityEngine"), hashStr("Component"));
		static Il2CppWrapProperty* go = comp->GetProperty(hashStr("gameObject"));

		return go->GetValueAs<GameObject*>(c);
	}

	Il2CppString* ToString() {
		static Il2CppWrapClass* goc = unityengine_core->GetClass(Il2CppWrap::hashStr("UnityEngine"), Il2CppWrap::hashStr("GameObject"));
		static Il2CppWrapMethod* ts = goc->GetMethod("ToString", 0);

		typedef Il2CppString* (__fastcall* TSFunc)(GameObject* __this);
		return ts->GetPointerAs<TSFunc>()(this);
	}
};