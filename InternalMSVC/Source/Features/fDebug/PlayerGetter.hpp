#pragma once

class __declspec(uuid("1a7b2ba9-4346-443a-a5cf-8adac0fd071c")) PlayerGetter : public Feature {
public:
	const wchar_t* Name() override {
		return L"Debug";
	}

	void Start() override;

	void TestFunc();
};