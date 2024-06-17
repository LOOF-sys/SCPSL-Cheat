#pragma once

class GameObject;
class Transform;
class Component : public Il2CppWrapObject {
public:
	GameObject* GetGameObject();
	Transform* GetTransform();

	Il2CppWrapString* ToString() {
		static Il2CppWrapMethod* ts = nullptr;
		if (!ts) {
			auto k = GetClass()->GetMethod(I2CHS("ToString"), Il2CppWrapMethodSig::CreateAsI64(0));
			if (!k)
				return nullptr;

			ts = k;
		}

		return ts->GetAs<Il2CppWrapString* (__fastcall*)(Component*)>()(this);
	}
};