#pragma once

enum HitboxType : int {
	HitboxType_Body,
	HitboxType_Limb,
	HitboxType_Head
};

class HitboxIdentity : public Component {
public:
	static Il2CppWrapClass* GetClass();

	HitboxType GetType() {
		return (HitboxType)GetFieldValue<int>(I2CHS("_dmgMultiplier"));
	}
	Vector3 GetPosition() {
		return GetPropValue<Vector3>(I2CHS("CenterOfMass"));
	}
};