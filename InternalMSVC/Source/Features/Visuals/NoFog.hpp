#pragma once

class __declspec(uuid("0a3dd74e-1fde-4ad8-badb-308d02fcf480")) NoFog : public Feature {
public:
	const wchar_t* Name() override {
		return L"No Fog";
	}

	void Start() override;

	void OnEnable() override;
	void OnDisable() override;

	void OnConnect() override;
};