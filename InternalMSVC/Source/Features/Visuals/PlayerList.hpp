#pragma once

class __declspec(uuid("25e3ccb9-7988-4563-b1c5-4ab24642ccad")) PlayerList : public Feature {
public:
	struct DataEntry {

	};

	const wchar_t* Name() override {
		return L"Player List";
	}

	void Start() override;
	void Update() override;

	void OnConnect() override;
	void OnDisconnect() override;

	bool D2DInit() override;
	static void Render(CustomRenderTarget* rt, UINT w, UINT h);

	bool antiFilmMaker = false;
};