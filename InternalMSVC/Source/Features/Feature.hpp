#pragma once

struct FT_UpdateData {
public:
	ReferenceHub* hub;
	bool isAlive;
	ETeam team;

	Vector3 pos; // Position in world space
	Vector3 spos; // Position on screen
	bool isVisible;
};

class Feature {
public:
	virtual const wchar_t* Name() = 0;
	virtual const wchar_t* Status(bool* hasStatus) { *hasStatus = false; return nullptr; }
	virtual bool ShowInList() { return true; }
	virtual bool StatusUpdated() { return false; }

	virtual void Start() = 0;
	virtual void Update() {}
	virtual void UpdateWithPlr(FT_UpdateData plr, bool isLocal) {}

	virtual void OnEnable() {}
	virtual void OnDisable() {}

	virtual void OnConnect() {}
	virtual void OnDisconnect() {}

#pragma region Direct 2D

	// Called when basic stuff from D2D has been created
	virtual bool D2DInit() { return true; }
	// Called when d2d's render target was created
	virtual void RTInit(CustomRenderTarget* rt) {}

	// Render wont be added due to it having much bigger performance impact than these calls

	// Called before d2d's render target is destroyed
	virtual void RTDestroy() {}
	// Called before d2dFactory, dwriteFactory is destroyed
	virtual void D2DDestroy() {}

#pragma endregion

	virtual bool OnKeyDown(uint32_t keycode) { return false; }
	virtual bool OnKey(uint32_t keycode) { return false; }
	virtual bool OnKeyUp(uint32_t keycode) { return false; }

	static void InvalidateColors();
	void SetToggle(bool tgl) {
		IsActive = tgl;
		if (m_bptrInternal)
			*m_bptrInternal = tgl;

		if (IsActive)
			OnEnable();
		else OnDisable();
	}
	void Toggle() {
		SetToggle(!IsActive);
	}

	bool IsActive = false;
	bool CallUpdatePlrs = false;
	bool UsesUnityInput = false;

protected:
	static Color* TeamToColor(ETeam t);
	static bool IsFriendly(ETeam myTeam, ETeam pTeam, bool dclassAsTeam = false);

	// This should be used for faster <IsActive> access
	bool* m_bptrInternal = nullptr;
};