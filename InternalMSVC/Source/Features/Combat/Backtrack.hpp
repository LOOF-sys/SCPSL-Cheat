#pragma once

class __declspec(uuid("95194994-5fb5-4364-8606-af513fb0680f")) Backtrack : public Feature {
public:
	struct Record {
	public:

		Record* next;
	};

	const wchar_t* Name() override {
		return nullptr;
	}
	bool ShowInList() override {
		return false;
	}

	void Start() override {
		CallUpdatePlrs = true;
	}
	void UpdateWithPlr(FT_UpdateData plr, bool isLocal) override;

	void OnDisable() override;

	void OnConnect() override;
	void OnDisconnect() override;
};