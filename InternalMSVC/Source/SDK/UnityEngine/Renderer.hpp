#pragma once

class Renderer : public Component {
public:
	static Il2CppWrapClass* GetClass();

	void GetBounds(Bounds* b);
	bool IsEnabled();
	bool IsVisible();

	Il2CppWrapArray* GetMaterials();

	//TODO: Extend this class with more functions
};