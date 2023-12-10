#pragma once

struct Vector3;
class Transform : public Component {
public:
	Vector3 GetPosition() {
		static Il2CppWrapMethod* get = nullptr;
		if (!get) {
			auto k = GetClass()->GetProperty(i2cHashStr("position"));
			if (!k)
				return {};

			get = (Il2CppWrapMethod*)k->get;
		}

		return get->GetAs<Vector3(__fastcall*)(Transform*)>()(this);
	}
	void SetPosition(Vector3 vec) {
		static Il2CppWrapMethod* set = nullptr;
		if (!set) {
			auto k = GetClass()->GetProperty(i2cHashStr("position"));
			if (!k)
				return;

			set = (Il2CppWrapMethod*)k->set;
		}

		set->GetAs<void(__fastcall*)(Transform*, Vector3)>()(this, vec);
	}

	Vector3 Forward() {
		return GetPropValue<Vector3>(I2CHS("forward"));
	}
	Vector3 Up() {
		return GetPropValue<Vector3>(I2CHS("up"));
	}

	Transform* GetParent() {
		static Il2CppWrapMethod* get = nullptr;
		if (!get) {
			auto k = GetClass()->GetMethod(i2cHashStr("GetParent"), 0);
			if (!k)
				return nullptr;

			get = k;
		}

		return get->GetAs<Transform* (__fastcall*)(Transform*)>()(this);
	}
};