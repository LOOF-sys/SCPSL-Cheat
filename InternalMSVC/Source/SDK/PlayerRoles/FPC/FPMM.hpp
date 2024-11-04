#pragma once

class FPMModule : public Component {
public:
	static Il2CppWrapClass* GetClass();

	CharacterModel* GetCharModel();
	CharacterController* GetCharController();
};