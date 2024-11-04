#include "../../Source.hpp"

#pragma region Types & Definitions

// This contains everything thats used for rendering
struct ESPData {
	bool updating : 1; // This wont do anything when used in hook mode
	bool isDataValid : 1; // Indicates that the player has renderers
	bool canSeeTop : 1;
	bool canSeeBottom : 1;
	
	// The Positions for the ESP box
	Vector2 topleft;
	Vector2 bottomright;

	// Data rendered
	uint32_t plrNameLen;
	wchar_t* plrName;

	uint32_t plrInfoLen;
	wchar_t* plrInfo;

	uint32_t plrItemLen;
	wchar_t* plrItem;

	/*uint32_t plrIdLen;
	wchar_t* plrId;*/

	Color* color;
};

#define SIZEBUFFER_SIZE 32
#define FONTSIZE 12
#define SPACE_BETWEEN_LINES 2

#pragma endregion
#pragma region Variables

static PlayerESP* myInst = nullptr;
static std::vector<ESPData*> toBeDeleted;
static std::map<ReferenceHub*, ESPData*> oldData;
static std::map<ReferenceHub*, ESPData*> renderData;

static char* sizeBuffer = nullptr;

static IDWriteTextFormat* m_txtFormat = nullptr;

static Color* m_cTest = nullptr;

#pragma endregion
#pragma region Functions

// Creates a text in this format: "<role name> [<x distance>m]"
static wchar_t* CreateInfo(Il2CppWrapString* role, uint32_t distance, uint32_t* len) {
	memset(sizeBuffer, 0, SIZEBUFFER_SIZE); // Clear the buffer

	size_t rsize = role->len;
	size_t dsize = 4; // This includes " [????m]"
	_itoa(distance, sizeBuffer, 10);
	size_t ssize = Functions::strlen(sizeBuffer);

	size_t full = rsize + dsize + ssize;
	*len = full;

	wchar_t* info = (wchar_t*)calloc(full, sizeof(wchar_t));
	memcpy(info, &role->chars, rsize * sizeof(wchar_t));
	memcpy(info + rsize, L" [", 2 * sizeof(wchar_t));
	for (size_t i = 0; i < ssize; i++)
		info[rsize + 2 + i] = sizeBuffer[i];
	memcpy(info + rsize + 2 + ssize, L"m]", 2 * sizeof(wchar_t));

	return info;
}
static void DeleteData(ESPData* data) {
	if (!data)
		return;

	free(data->plrInfo);

	delete data;
}

#pragma endregion


void PlayerESP::Start() {
	myInst = this;

	m_cTest = Color32::ToNormal(220, 100, 10, 180);

	sizeBuffer = (char*)malloc(SIZEBUFFER_SIZE);

	CallUpdatePlrs = true;

	Config::AddEntry(hashWideString(L"PlayerESP"), &IsActive);
}
void PlayerESP::Update() {
	for (std::map<ReferenceHub*, ESPData*>::iterator it = oldData.begin(); it != oldData.end(); it++) {
		ReferenceHub* hub = it->first;
		if (!hub)
			continue;

		// This system should not have a memory leak anymore
		ESPData* data = it->second;
		if (data)
			toBeDeleted.push_back(data);
		
		renderData.erase(hub);
	}

	oldData = renderData;
}
void PlayerESP::UpdateWithPlr(FT_UpdateData data, bool isLocal) {
	if (!IsActive)
		return;
	if (isLocal)
		return;
	if (!data.isAlive)
		return;
	if (!data.isVisible || !_g->MainCamera)
		return;

	PlayerRoleBase* role = data.hub->GetRoleManager()->GetRole();
	if (role->GetRoleType() == ERoleType_SCP079)
		return;

	CharacterModel* model = data.hub->GetModel();
	Il2CppWrapArray* renders = model->GetRenderers();

	bool created = false;
	ESPData* esp = renderData[data.hub];
	if (!esp) {
		if (!renders)
			return;

		esp = new ESPData();

		AuthManager* am = data.hub->GetAuthManager();
		NicknameSync* ns = data.hub->GetNicknameSync();
		if (!am || !ns->IsNickSet()) {
			delete esp;
			return;
		}

		Il2CppWrapString* nick = ns->GetDisplayName();
		//Il2CppWrapString* usrid = am->GetSteamID();

		esp->plrName = Functions::FixTMProText(nick, &esp->plrNameLen);
		/*if (!usrid || usrid->len <= 0) {
			esp->plrId = (wchar_t*)L"Unknown id";
			esp->plrIdLen = 11;
		}
		else if (am->HasDNT()) {
			esp->plrId = (wchar_t*)L"DNT";
			esp->plrIdLen = 4;
		}
		else {
			esp->plrId = &usrid->chars;
			esp->plrIdLen = usrid->len;
		}*/

		created = true;
	}
	else oldData.erase(data.hub);

	esp->isDataValid = renders != nullptr;
	if (renders) { 
		bool set = false;
		Bounds box;

		for (size_t i = 0; i < renders->max_len; i++) {
			Renderer* rend = renders->GetValue<Renderer*>(i, nullptr);
			if (!rend)
				continue;

			Bounds bb;
			rend->GetBounds(&bb);

			if (!set) {
				memcpy(&box, &bb, sizeof(Bounds));
				set = true;
				continue;
			}

			box.Encapsulate(bb);
		}

		Vector3 center = box.m_Center;
		if (role->GetRoleType() == ERoleType_SCP0492) {
			center += model->GetTransform()->Forward() / 8.f;
		}	

		Vector3 head = center;
		Vector3 feet = center;

		float val = box.m_Extents.y;
		head.y += val;
		feet.y -= val;

		/*if (data.team == ETeam_FoundationForces || data.team == ETeam_OtherAlive)
			head.y -= val / 2.f;*/

		Vector3 tmp = _g->MainCamera->W2S(center);
		Vector3 sHeadPos = _g->MainCamera->W2S(head);
		Vector3 sFeetPos = _g->MainCamera->W2S(feet);
 
		float height = (sHeadPos.y - sFeetPos.y);
		float width = height / 2; // width is also used for just half of height

		float x = tmp.x - (width / 2);
		//float y = tmp.y - width; // width due to it being calculated as <height / 2>

		Vector2* topLeft = &esp->topleft;
		Vector2* bottomright = &esp->bottomright;

		wchar_t* oldInfo = esp->plrInfo;
		ItemIdentifier* ii = new ItemIdentifier();
		if (data.inv) {
			ItemIdentifier ii2 = data.inv->GetNetworkItem();
			memcpy(ii, &ii2, sizeof(ItemIdentifier));
		}

		esp->updating = true;
		topLeft->x = x;
		topLeft->y = sHeadPos.y;
		bottomright->x = x + width;
		bottomright->y = sFeetPos.y;

		esp->canSeeTop = sHeadPos.z > 0;
		esp->canSeeBottom = sFeetPos.z > 0;

		esp->plrInfo = CreateInfo(role->GetRoleName(), tmp.z, &esp->plrInfoLen);
		if (ii)
			esp->plrItem = TranslationReader::GetItemName(ii->itemType, &esp->plrItemLen, true);

		esp->color = TeamToColor(data.team);
		esp->updating = false;

		delete ii;

		if (oldInfo)
			free(oldInfo);
	}

	if (created)
		renderData[data.hub] = esp;
}
void PlayerESP::OnDisconnect() {
	for (ESPData* data : toBeDeleted)
		DeleteData(data);
	for (std::map<ReferenceHub*, ESPData*>::iterator it = renderData.begin(); it != renderData.end(); it++) {
		DeleteData(it->second);
	}
	renderData.clear();
	oldData.clear();
}
void PlayerESP::OnDisable() {
	OnDisconnect();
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

	for (ESPData* data : toBeDeleted)
		DeleteData(data);
	toBeDeleted.clear();

	std::map<ReferenceHub*, ESPData*> current = renderData;
	for (std::map<ReferenceHub*, ESPData*>::iterator it = current.begin(); it != current.end(); it++) {
		ESPData* ptr = it->second;
		if (!ptr)
			continue;
		if (!ptr->isDataValid)
			continue;
		
		// Wait for the game thread to update the player
		while (ptr->updating)
			Sleep(1);

		// Deref the pointer so we get the updated values without the game being able to fuck our render
		ESPData data = *ptr;

		Vector2 v2_p1 = data.topleft;
		v2_p1.y = h - v2_p1.y;

		Vector2 v2_p2 = data.bottomright;
		v2_p2.y = h - v2_p2.y;

		constexpr int num_texts_center = 2; // Number of texts in the center
		constexpr float LineSize = FONTSIZE + SPACE_BETWEEN_LINES;
		constexpr float TextSizeCenter = LineSize * num_texts_center + SPACE_BETWEEN_LINES;

		D2D1_RECT_F box = D2D1::RectF(
			v2_p1.x, v2_p1.y,
			v2_p2.x, v2_p2.y
		);

		bool isOriginDown = false;
		D2D1_POINT_2F origin;
		if (((v2_p1.y - TextSizeCenter) < 0 && v2_p2.y >= 0) || (data.canSeeBottom && !data.canSeeTop)) {
			origin = D2D1::Point2F(0, box.bottom + SPACE_BETWEEN_LINES);
			isOriginDown = true;
		}
		else {
			origin = D2D1::Point2F(0, box.top - (FONTSIZE + SPACE_BETWEEN_LINES) * num_texts_center - SPACE_BETWEEN_LINES);
		}

		ID2D1SolidColorBrush* boxCol = myInst->espColor->GetBrush(rt);
		ID2D1SolidColorBrush* col = nullptr;
		if (!data.color)
			col = boxCol;
		else col = data.color->GetBrush(rt);

		DWRITE_TEXT_METRICS m{ 0 };
		IDWriteFactory* fac = D2DRenderer::GetWriteFactory();
		IDWriteTextLayout* plrName = nullptr;
		IDWriteTextLayout* plrInfo = nullptr;
		IDWriteTextLayout* plrWpn = nullptr;
		//IDWriteTextLayout* plrID = nullptr;

		float centerOffset = (v2_p2.x - v2_p1.x) / 2.f;

		// Create text layouts
		fac->CreateTextLayout(data.plrName, data.plrNameLen, m_txtFormat, w, h, &plrName);
		fac->CreateTextLayout(data.plrInfo, data.plrInfoLen, m_txtFormat, w, h, &plrInfo);
		fac->CreateTextLayout(data.plrItem, data.plrItemLen, m_txtFormat, w, h, &plrWpn);
		//fac->CreateTextLayout(data.plrId, data.plrIdLen, m_txtFormat, w, h, &plrID);

		// Render the information
		if (data.canSeeTop && data.canSeeBottom)
			rt->DrawRectangle(box, boxCol);

		// Render the center info
		if (!plrName) {
			D2D1_RECT_F pbox = D2D1::RectF(box.left, origin.y, box.left + 100, origin.y + (FONTSIZE + SPACE_BETWEEN_LINES));
			
			rt->DrawTextW(
				data.plrName,
				data.plrNameLen,
				m_txtFormat,
				pbox,
				col
			);
		}
		else {
			plrName->GetMetrics(&m);
			origin.x = (box.left + centerOffset) - m.width / 2.f;
			rt->DrawTextLayout(origin, plrName, col);
			plrName->Release();
		}
		origin.y += LineSize;

		if (!plrInfo) {
			D2D1_RECT_F pbox = D2D1::RectF(box.left, origin.y, box.left + 100, origin.y + (FONTSIZE + SPACE_BETWEEN_LINES));

			rt->DrawTextW(
				data.plrInfo,
				data.plrInfoLen,
				m_txtFormat,
				pbox,
				col
			);
		}
		else {
			plrInfo->GetMetrics(&m);
			origin.x = (box.left + centerOffset) - m.width / 2.f;
			rt->DrawTextLayout(origin, plrInfo, col);
			plrInfo->Release();
		}
		origin.y += LineSize;

		if (!isOriginDown)
			origin.y = box.bottom + SPACE_BETWEEN_LINES;

		if (!plrWpn) {
			D2D1_RECT_F pbox = D2D1::RectF(box.left, origin.y, box.left + 100, origin.y + (FONTSIZE + SPACE_BETWEEN_LINES));
		
			rt->DrawTextW(
				data.plrItem,
				data.plrItemLen,
				m_txtFormat,
				pbox,
				col
			);
		}
		else {
			plrWpn->GetMetrics(&m);
			origin.x = (box.left + centerOffset) - m.width / 2.f;
			rt->DrawTextLayout(origin, plrWpn, col);
			plrWpn->Release();
		}
		origin.y += LineSize;

		/*if (!plrID) {
			D2D1_RECT_F pbox = D2D1::RectF(box.left, origin.y, box.left + 100, origin.y + (FONTSIZE + SPACE_BETWEEN_LINES));

			rt->DrawTextW(
				data.plrId,
				data.plrIdLen,
				m_txtFormat,
				pbox,
				col
			);
		}
		else {
			plrID->GetMetrics(&m);
			origin.x = (box.left + centerOffset) - m.width / 2.f;
			rt->DrawTextLayout(origin, plrID, col);
			plrID->Release();
		}
		origin.y += LineSize;*/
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
