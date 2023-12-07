#pragma once

class __declspec(uuid("0c03bc54-78da-4bcc-84fe-9c0e6db267b7")) RecoilReducer : public Feature {
public:
	const wchar_t* Name() override {
		return L"Recoil";
	}
	const wchar_t* Status(bool* has) override {
		*has = true;
		return noRecoil ? L"Removed" : L"Reduction";
	}
	bool StatusUpdated() override;

	void Start() override;

	void OnEnable() override;
	void OnDisable() override;

	float reduction = 2.f;
	bool noRecoil = false;
};