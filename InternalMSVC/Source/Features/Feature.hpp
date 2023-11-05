#pragma once

class Feature {
public:
	virtual void Start() = 0;
	virtual void Update() {}

	virtual void OnEnable() {}
	virtual void OnDisable() {}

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

protected:
	// This should be used for faster <IsActive> access
	bool* m_bptrInternal = nullptr;
};