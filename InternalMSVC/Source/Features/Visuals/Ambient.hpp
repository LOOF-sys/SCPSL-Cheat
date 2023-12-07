#pragma once

class __declspec(uuid("8d9dbb14-7cd4-11ee-b962-0242ac120002")) Ambient : public Feature {
public:
	const wchar_t* Name() override {
		return L"Ambient";
	}

	void Start() override;

	void OnEnable() override;
	void OnDisable() override;

	Keybind* keybind = nullptr;
};