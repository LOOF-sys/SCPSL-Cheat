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

	static void Render(CustomRenderTarget*, UINT w, UINT h);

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