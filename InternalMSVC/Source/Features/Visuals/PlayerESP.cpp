#include "../../Source.hpp"

#pragma region Types & Definitions

struct ESPData {
	bool updating; // This wont do anything when used in hook mode

	Il2CppWrapString* name;
	Color* color;

	Vector3 pos;

	// D2D stuff
	IDWriteTextLayout* lname;
};

#pragma endregion
#pragma region Variables

static PlayerESP* myInst = nullptr;
static std::map<ReferenceHub*, ESPData*> oldData;
static std::map<ReferenceHub*, ESPData*> renderData;

static IDWriteTextFormat* m_txtFormat = nullptr;

#pragma endregion

void PlayerESP::Start() {
	myInst = this;

	CallUpdatePlrs = true;
}
void PlayerESP::Update() {
	for (std::map<ReferenceHub*, ESPData*>::iterator it = oldData.begin(); it != oldData.end(); it++) {
		ReferenceHub* hub = it->first;
		if (!hub)
			continue;

		renderData.erase(hub);
	}
}
void PlayerESP::UpdateWithPlr(FT_UpdateData data, bool isLocal) {
	if (!IsActive)
		return;
	if (isLocal) {
		oldData = renderData;
		return;
	}
	if (!data.isAlive || !data.isVisible)
		return;

	ESPData* esp = renderData[data.hub];
	bool created = false;
	if (!esp) {
		esp = new ESPData();

		NicknameSync* ns = data.hub->GetNicknameSync();
		esp->name = ns->GetDisplayName();
		created = true;
	}
	else oldData.erase(data.hub);

	esp->updating = true;
	esp->color = TeamToColor(data.team);
	esp->pos = data.spos;
	esp->updating = false;

	if (created)
		renderData[data.hub] = esp;
}

void PlayerESP::OnDisable() {
	for (std::map<ReferenceHub*, ESPData*>::iterator it = renderData.begin(); it != renderData.end(); it++) {
		ESPData* data = it->second;
		if (!data)
			continue;

		if (data->lname) 
			data->lname->Release();

		delete data;
	}
	renderData.clear();
}

#pragma region Rendering

bool PlayerESP::D2DInit() {
	if (!D2DRenderer::CreateFormat(L"Verdana", 12, &m_txtFormat)) {
#if !PRODUCTION
		logger->Error("[PESP]: Failed to creatre format");
#else
		logger->Error("[0x3_1]: 0x1");
#endif // !PRODUCTION
		return false;
	}

	return true;
}

void PlayerESP::Render(CustomRenderTarget* rt, UINT w, UINT h) {
	if (!myInst || !myInst->IsActive || !_g->IsConnected)
		return;

	std::map<ReferenceHub*, ESPData*> current = renderData;
	for (std::map<ReferenceHub*, ESPData*>::iterator it = current.begin(); it != current.end(); it++) {
		ESPData* ptr = it->second;
		if (!ptr)
			continue;

		// Wait for the game thread to update the player
		while (ptr->updating)
			Sleep(1);

		// Deref the pointer so we get the updated values without the game being able to fuck our render
		ESPData data = *ptr;
		Vector3 spos = data.pos;
		spos.y = h - spos.y;

		Il2CppWrapString* nick = data.name;
		D2D1_RECT_F box = D2D1::RectF(spos.x, spos.y, spos.x + 100, spos.y + 14);

		Color* col = data.color;
		if (!col)
			col = myInst->espColor;

		rt->DrawTextW(
			&nick->chars,
			nick->len,
			m_txtFormat,
			box,
			col->GetBrush(rt)
		);
	}
}

void PlayerESP::RTDestroy() {
	for (std::map<ReferenceHub*, ESPData*>::iterator it = renderData.begin(); it != renderData.end(); it++) {
		ESPData* data = it->second;
		if (!data)
			continue;

		if (data->lname) {
			data->lname->Release();
			data->lname = nullptr;
		}
	}

	if (espColor)
		espColor->InvalidateBrushes();
}
void PlayerESP::D2DDestroy() {
	OnDisable();
}

#pragma endregion
