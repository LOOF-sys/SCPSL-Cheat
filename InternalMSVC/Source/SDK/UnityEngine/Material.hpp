#pragma once

class Color;
class Material : public Il2CppWrapObject {
public:
	static Il2CppWrapClass* GetClass();

	void SetColor(Color* col); // Sets the color property of "_Color"
	void SetTexture(void* tex);

	void* GetShader();
};