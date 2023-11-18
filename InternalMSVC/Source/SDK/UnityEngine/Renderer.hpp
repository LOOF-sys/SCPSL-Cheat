#pragma once

class Renderer : public Component {
public:
	static Il2CppWrapClass* GetClass();

	Bounds GetBounds();
	bool IsVisible();

	//TODO: Extend this class with more functions
};