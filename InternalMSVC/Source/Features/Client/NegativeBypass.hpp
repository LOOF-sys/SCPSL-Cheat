#pragma once

class __declspec(uuid("4d6fcdeb-ea46-48cc-93cf-7c8ab190fc09")) NegativeBypass : public Feature {
public:
	const wchar_t* Name() override {
		return L"Negative bypass";
	}

	void Start() override;

	void OnEnable() override;
	void OnDisable() override;
};