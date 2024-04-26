#pragma once

class __declspec(uuid("12648b88-2843-46ca-a772-555e11d48124")) CrosshairManager : public Feature {
public:
	const wchar_t* Name() override {
		return L"Crosshair";
	}

	void Start() override;

	static void Render(CustomRenderTarget* rt, UINT w, UINT h);
	void RTDestroy() override;

	// This should be accessed only by the manager
	bool crossDoRotation = false;
	float crossRotateSpeed = 3.f;

	// This is the variables to be used by the crosshair drawing function
	Color* crossColor = Color32::ToNormal(50, 0, 40);
	float crossSize = 10.f;
	float crossThickness = 1.f;
};