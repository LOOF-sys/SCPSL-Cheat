#pragma once

class __declspec(uuid("bc90b80f-55bf-4546-8b4e-e11a657f353a")) Noclip : public Feature {
public:
	const wchar_t* Name() override {
		return L"Noclip";
	}

	void Start() override;

	void OnEnable() override;
	void OnDisable() override;

	Keybind* keybind = nullptr;
};