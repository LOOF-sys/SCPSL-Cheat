#include "../../Source.hpp"

#pragma region Types & Definitions

struct ESPData {
	bool updating; // This wont do anything when used in hook mode

	Il2CppWrapString* name;
	wchar_t* info; // Role and distance
	size_t infoLen;
	Color* color;

	Vector3 pos;
};

#define SIZEBUFFER_SIZE 32
#define FONTSIZE 12
#define SPACE_BETWEEN_LINES 2

#pragma endregion
#pragma region Variables

static PlayerESP* myInst = nullptr;
static std::map<ReferenceHub*, ESPData*> oldData;
static std::map<ReferenceHub*, ESPData*> renderData;

static char* sizeBuffer = nullptr;

static IDWriteTextFormat* m_txtFormat = nullptr;

#pragma endregion
#pragma region Functions

// Creates a text in this format: "<role name> [<x distance>m]"
static wchar_t* CreateInfo(Il2CppWrapString* role, uint32_t distance, size_t* len) {
	memset(sizeBuffer, 0, SIZEBUFFER_SIZE); // Clear the buffer

	size_t rsize = role->len;
	size_t dsize = 4; // This includes " [????m]"
	_itoa(distance, sizeBuffer, 10);
	size_t ssize = Functions::strlen(sizeBuffer);

	size_t full = rsize + dsize + ssize;
	*len = full;

	wchar_t* info = new wchar_t[full];
	memcpy(info, &role->chars, rsize * sizeof(wchar_t));
	memcpy(info + rsize, L" [", 2 * sizeof(wchar_t));
	for (size_t i = 0; i < ssize; i++)
		info[rsize + 2 + i] = sizeBuffer[i];
	memcpy(info + rsize + 2 + ssize, L"m]", 2 * sizeof(wchar_t));

	return info;
}

#pragma endregion


void PlayerESP::Start() {
	myInst = this;
	sizeBuffer = (char*)malloc(SIZEBUFFER_SIZE);

	CallUpdatePlrs = true;

	Config::AddEntry(hashWideString(L"PlayerESP"), &IsActive);
}
void PlayerESP::Update() {
	for (std::map<ReferenceHub*, ESPData*>::iterator it = oldData.begin(); it != oldData.end(); it++) {
		ReferenceHub* hub = it->first;
		if (!hub)
			continue;

		// Yes there will still be a memory leak but atleast not a big one
		// anyways all the data gets cleared when you disconnect or the game restarts
		ESPData* data = it->second;
		if (data && data->info) {
			data->updating = true;

			delete[] data->info;
			data->info = nullptr;
			data->infoLen = 0;

			data->updating = false;
		}

		/* This may cause a crash when used in overlay mode
		if (data) {
			delete data;
			renderData[hub] = nullptr;
		}*/

		renderData.erase(hub);
	}

	oldData = renderData;
}
void PlayerESP::UpdateWithPlr(FT_UpdateData data, bool isLocal) {
	if (!IsActive)
		return;
	if (isLocal)
		return;
	if (!data.isAlive || !data.isVisible)
		return;

	ESPData* esp = renderData[data.hub];
	bool created = false;
	if (!esp) {
		esp = new ESPData();

		NicknameSync* ns = data.hub->GetNicknameSync();
		if (!ns->IsNickSet()) {
			delete esp;
			return;
		}

		esp->name = ns->GetDisplayName();
		created = true;
	}
	else oldData.erase(data.hub);

	PlayerRoleBase* role = data.hub->GetRoleManager()->GetRole();
	Il2CppWrapString* roleName = role->GetRoleName();

	wchar_t* oldInfo = esp->info;

	esp->updating = true;
	esp->color = TeamToColor(data.team);
	esp->pos = data.spos;
	esp->info = CreateInfo(roleName, data.spos.z, &esp->infoLen);
	esp->updating = false;

	if (oldInfo)
		delete[] oldInfo;
	if (created)
		renderData[data.hub] = esp;
}
void PlayerESP::OnDisconnect() {
	for (std::map<ReferenceHub*, ESPData*>::iterator it = renderData.begin(); it != renderData.end(); it++) {
		ESPData* data = it->second;
		if (!data)
			continue;

		if (data->info)
			delete[] data->info;

		delete data;
	}
	renderData.clear();
}
void PlayerESP::OnDisable() {
	for (std::map<ReferenceHub*, ESPData*>::iterator it = renderData.begin(); it != renderData.end(); it++) {
		ESPData* data = it->second;
		if (!data)
			continue;

		if (data->info)
			delete[] data->info;

		delete data;
	}
	renderData.clear();
}

#pragma region Rendering

bool PlayerESP::D2DInit() {
	if (!D2DRenderer::CreateFormat(L"Verdana", FONTSIZE, &m_txtFormat)) {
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
		ID2D1SolidColorBrush* brush = col->GetBrush(rt); // Crash here

		DWRITE_TEXT_METRICS m{ 0 };
#define NUMBER_OF_LINES 2
		D2D1_POINT_2F origin = D2D1::Point2F(0, spos.y - ((FONTSIZE + SPACE_BETWEEN_LINES * (NUMBER_OF_LINES - 1)) / NUMBER_OF_LINES));
		IDWriteFactory* fac = D2DRenderer::GetWriteFactory(); // The factory must exist, cause if it wouldn't then we would exit on start
		IDWriteTextLayout* plrName = nullptr;
		IDWriteTextLayout* plrInfo = nullptr;

		fac->CreateTextLayout(nick->GetString(), nick->len, m_txtFormat, w, h, &plrName);
		if (!plrName) {
			rt->DrawTextW(
				&nick->chars,
				nick->len,
				m_txtFormat,
				box,
				brush
			);

			continue;
		}
		if (data.info && data.infoLen > 0)
			fac->CreateTextLayout(data.info, data.infoLen, m_txtFormat, w, h, &plrInfo);

		plrName->GetMetrics(&m);
		origin.x = spos.x - m.width / 2.f;
		rt->DrawTextLayout(origin, plrName, brush);
		plrName->Release();

		if (plrInfo) {
			plrInfo->GetMetrics(&m);
			origin.x = spos.x - m.width / 2.f;
			origin.y += FONTSIZE + SPACE_BETWEEN_LINES;
			rt->DrawTextLayout(origin, plrInfo, brush);

			plrInfo->Release();
		}
	}
}

void PlayerESP::RTDestroy() {
	if (espColor)
		espColor->InvalidateBrushes();
}
void PlayerESP::D2DDestroy() {
	OnDisable();
}

#pragma endregion
