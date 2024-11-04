#pragma once

class CharacterController : public Collider {
public:
	static Il2CppWrapClass* GetClass();

	void SetStepOffset(float off);
	float GetStepOffset();

	void SetHeight(float h);
	float GetHeight();
};