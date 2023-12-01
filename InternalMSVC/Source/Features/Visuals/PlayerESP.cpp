#include "../../Source.hpp"

struct ESPData {
public:
	bool updated; // This exists to mitigate memory leaks

	Il2CppWrapString* name;
	wchar_t* role;
	wchar_t* item;

	Color* color;

	Vector3 pos;
	Bounds bounds;
};

PlayerESP* myInst = nullptr;
static std::map<ReferenceHub*, ESPData*> renderData;
std::map<ETeam, Color*> teamToColor;

void PlayerESP::Start() {
	myInst = this;

	CallUpdatePlrs = true;

	teamToColor[ETeam_SCP] = new Color32(220, 0, 0);
	teamToColor[ETeam_FoundationForces] = new Color32(20, 80, 220);
	teamToColor[ETeam_ChaosInsurgency] = new Color32(0, 120, 30);
	teamToColor[ETeam_Scientists] = new Color32(220, 190, 60);
	teamToColor[ETeam_ClassD] = new Color32(230, 110, 20);
	teamToColor[ETeam_Dead] = new Color32(100, 100, 100);
	teamToColor[ETeam_OtherAlive] = new Color32(210, 20, 190);
}
void PlayerESP::UpdateWithPlr(FT_UpdateData data, bool isLocal) {
	if (!IsActive || isLocal)
		return;
	if (!data.isAlive || !data.isVisible)
		return;

	ESPData* esp = renderData[data.hub];
	if (!esp) {
		esp = new ESPData();

		NicknameSync* ns = data.hub->GetNicknameSync();
		esp->name = ns->GetDisplayName();
	}

	esp->updated = true;
	esp->color = teamToColor[data.team];
	esp->pos = data.spos;

	renderData[data.hub] = esp;
}

static IDWriteTextFormat* txtFormat = nullptr;
void PlayerESP::Render(CustomRenderTarget* rt, UINT w, UINT h) {
	if (!myInst->IsActive && !_g->IsConnected())
		return;

	if (!rt->CreateFormat(L"Verdana", 12, &txtFormat)) {
		logger->Error("PE: Failed to create format");
		return;
	}

	std::map<ReferenceHub*, ESPData*> current = renderData;
	for (std::map<ReferenceHub*, ESPData*>::iterator it = current.begin(); it != current.end(); it++) {
		ESPData* data = it->second;

		if (!data) 
			continue;
		
		if (!data->updated) {
			renderData.erase(it->first);

			delete data;

			continue;
		}

		Vector3 spos = data->pos;
		spos.y = h - spos.y;

		data->updated = false;

		Il2CppWrapString* plrName = data->name;
		D2D1_RECT_F box = D2D1::RectF(spos.x, spos.y, spos.x + 100, spos.y + 14);

		Color* col = data->color;
		if (!col)
			col = myInst->espColor;

		rt->DrawTextW(plrName->GetString(), plrName->len, txtFormat, box, col->GetBrush(rt));
	}
}

void PlayerESP::OnDisable() {
	for (std::map<ReferenceHub*, ESPData*>::iterator it = renderData.begin(); it != renderData.end(); it++) {
		ESPData* data = it->second;

		delete data;
	}

	renderData.clear();
}