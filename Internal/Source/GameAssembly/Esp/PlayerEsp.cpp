#include "../../Source.hpp"
#include "sdk/Include.hpp"
#include "sdk/Camera.hpp"
#include "sdk/Renderer.hpp"
#include "..\..\Interface\D2D\Color.hpp"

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
bool doingUpdate = false;
std::map<ReferenceHub*, ESPData*> renderData;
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
void PlayerESP::UpdateWithPlr(ReferenceHub* rh, bool isLocal) {
	if (!IsActive)
		return;

	if (isLocal || !rh->IsAlive())
		return;

	doingUpdate = true;

	ESPData* data = renderData[rh];
	if (!data) {
		data = new ESPData();

		NicknameSync* ns = rh->GetNicknameSync();
		data->name = ns->GetDisplayName();
	}

	data->updated = true;
	data->color = teamToColor[rh->GetTeam()];
	data->pos = rh->GetTransform()->GetPosition() + Vector3(0, 1, 0);

	renderData[rh] = data;
	doingUpdate = false;
}

static IDWriteTextFormat* txtFormat = nullptr;
void PlayerESP::Render(CustomRenderTarget* rt, UINT w, UINT h) {
	if (!myInst->IsActive && !_g->IsConnected())
		return;

	/*while (doingUpdate)
		continue;*/

	Camera* cam = rt->GetCamera();
	if (!cam) {
		return;
	}

	if (!rt->CreateFormat(L"Verdana", 12, &txtFormat)) {
		logger->Error("PE: Failed to create format");
		return;
	}

	for (std::map<ReferenceHub*, ESPData*>::iterator it = renderData.begin(); it != renderData.end(); it++) {
		ESPData* data = it->second;

		if (!data->updated) {
			continue;
		}

		Vector3 spos = cam->W2S(data->pos);
		if (spos.z < 0)
			continue;

		spos.y = h - spos.y;

		data->updated = false;

		Il2CppWrapString* plrName = data->name;
		D2D1_RECT_F box = D2D1::RectF(spos.x, spos.y, spos.x + 100, spos.y + 14);

		Color* col = data->color;
		if (!col)
			col = myInst->espColor;

		rt->DrawTextW(plrName->GetString(), plrName->len, txtFormat, box, col->GetBrush(rt)); //data->color->GetBrush(rt)
	}
}

void PlayerESP::OnDisable() {
	for (std::map<ReferenceHub*, ESPData*>::iterator it = renderData.begin(); it != renderData.end(); it++) {
		ESPData* data = it->second;

		delete data;
	}

	renderData.clear();
}