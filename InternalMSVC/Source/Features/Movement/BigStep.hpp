#pragma once

class __declspec(uuid("01907fdd-e090-78fc-b9da-e420be0ea287")) BigStep : public Feature {
public:
	const wchar_t* Name() override {
		return L"BigStep";
	}
	const wchar_t* Status(bool* has) override;
	bool StatusUpdated() override;

	void Start() override;

	void OnConnect() override;
	void OnDisconnect() override;

	void OnEnable() override;
	void OnDisable() override;

	Keybind* keybind = nullptr;
};