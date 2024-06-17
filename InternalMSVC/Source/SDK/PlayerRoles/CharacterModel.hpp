#pragma once

class CharacterModel : public Component {
public:
	static Il2CppWrapClass* GetClass();

	bool IsVisible();
	Il2CppWrapArray* GetRenderers();
};