#pragma once

class __declspec(uuid("69894b77-08c2-4c11-bd34-7074610df64e")) Electrician : public Feature {
public:
	const wchar_t* Name() override {
		return L"Electrician";
	}

	void Start() override;

	void OnEnable() override;
	void OnDisable() override;
};