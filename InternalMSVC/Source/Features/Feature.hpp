#pragma once

struct FT_UpdateData {
public:
	ReferenceHub* hub;
	bool isAlive;
	ETeam team;

	Vector3 spos; // Position on screen
	bool isVisible;
};

class Feature {
public:
	virtual void Start() = 0;
	virtual void Update() {}
	virtual void UpdateWithPlr(FT_UpdateData plr, bool isLocal) {}

	virtual void OnEnable() {}
	virtual void OnDisable() {}

	virtual void OnConnect() {}
	virtual void OnDisconnect() {}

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

protected:
	// This should be used for faster <IsActive> access
	bool* m_bptrInternal = nullptr;
};