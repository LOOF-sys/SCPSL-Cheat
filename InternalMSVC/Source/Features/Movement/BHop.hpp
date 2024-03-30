#pragma once

class __declspec(uuid("018e2e53-a3ef-7bb3-8840-e68775e3dfff")) BHop : public Feature {
public:
	const wchar_t* Name() override {
		return L"BHop";
	}

	void Start() override {
		UsesUnityInput = true;

		Config::AddEntry(hashWideString(L"BHop"), &IsActive);
	}
	void Update() override;

	void OnConnect() override;

	bool OnKeyDown(uint32_t keycode) override;
};