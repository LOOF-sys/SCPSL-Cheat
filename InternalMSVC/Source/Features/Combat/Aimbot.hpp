#pragma once

class __declspec(uuid("01861820-898a-4d3a-8b2a-fbda4befc925")) Aimbot : public Feature {
public:
	const wchar_t* Name() {
		return L"Aimbot";
	}

	void Start() override;
	void Update() override;
	void UpdateWithPlr(FT_UpdateData, bool) override;

	void OnConnect() override;

	bool D2DInit() override; // Used to get our text format
	void RTInit(CustomRenderTarget* rt) override; // Used to update the screen size (this can be removed after FOVChanger is added)
	static void Render(CustomRenderTarget*, UINT w, UINT h); // Renders the main stuff
	void RTDestroy() override; // Invalidates the colors
	void D2DDestroy() override; // deletes the colors

	int aimbotFOV = 10;
	bool dclassAsTeammate = false;
	bool friendlyFire = false;
	bool silentAim = true;

	HitboxType hitbox = HitboxType_Body;
	Color* fovColor = Color32::ToNormal(240, 20, 230);
	Color* fovSelectedColor = Color32::ToNormal(255, 255, 255);

	Keybind* aimbotKey = nullptr;

	// This will be here until i decide to remove it just incase some new problems occur
	bool debugMode = false;
	float angleLen = 1.f;
};