#pragma once

class Collider : public Component {
public:
	static Il2CppWrapClass* GetClass();

	void SetIsTrigger(bool val);
};