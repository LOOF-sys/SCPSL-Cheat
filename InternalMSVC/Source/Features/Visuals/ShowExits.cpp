#include "../../Source.hpp"

#pragma region Types & Definitions

enum TeleportType {
	Killer = 0,
	Exit = 1
};
class PocketDimTele : public Component {
public:
	TeleportType GetType() {
		return (TeleportType)GetFieldValue<int>(I2CHS("_type"));
	}
};

struct TeleData {
	bool updating;

	float x, y;
	wchar_t* text;
	uint32_t textLen;
};

#define SIZEBUFFER_SIZE 32
#define mapType std::map<void*, TeleData*>

#pragma endregion
#pragma region Variables

static ShowLarryExits* myInst = nullptr;
static Il2CppWrapClass* pocketTele = nullptr;

static uint16_t teleportCnt = 0;
static PocketDimTele** teleports = nullptr;
static char* sizeBuffer = nullptr;
static mapType teleData;

#pragma endregion
#pragma region Functions

static wchar_t* CreateText(TeleportType type, uint32_t distance, uint32_t* len) {
	memset(sizeBuffer, 0, SIZEBUFFER_SIZE);

	size_t tsize = 8;
	const wchar_t* ttext = L"Unknown";
	if (type == Exit) {
		tsize = 5;
		ttext = L"Safe";
	}

	size_t dsize = 4; // This includes " [????m]"
	_itoa(distance, sizeBuffer, 10);
	size_t ssize = Functions::strlen(sizeBuffer);

	size_t full = tsize + dsize + ssize;
	*len = full;

	wchar_t* text = new wchar_t[full];
	memcpy(text, ttext, tsize * sizeof(wchar_t));
	memcpy(text + tsize, L" [", 2 * sizeof(wchar_t));
	for (size_t i = 0; i < ssize; i++)
		text[tsize + 2 + i] = sizeBuffer[i];
	memcpy(text + tsize + 2 + ssize, L"m]", 2 * sizeof(wchar_t));

	return text;
}

#pragma endregion


void ShowLarryExits::Start() {
	myInst = this;
	sizeBuffer = (char*)malloc(SIZEBUFFER_SIZE);

	Config::AddEntry(hashWideString(L"ShowLarryExits"), &IsActive);

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return;

	pocketTele = img->GetClass(NS_EMPTY, I2CHS("PocketDimensionTeleport"));
	if (!pocketTele)
#if !PRODUCTION
		logger->Error("PocketTele not found");
#else
		logger->Error("[0x4]: 0x1");
#endif
}
void ShowLarryExits::Update() {
	if (stopUpdate)
		return;

	if (!IsActive || !_g->IsConnected)
		return;

	Camera* cam = Camera::GetMain();
	if (!cam || !teleports)
		return;

	for (uint16_t i = 0; i < teleportCnt; i++) {
		PocketDimTele* tele = teleports[i];
		if (!tele)
			continue;

		TeleData* data = teleData[tele];
		bool created = false;
		if (!data) {
			data = new TeleData();
			created = true;
		}

		Vector3 pos = tele->GetTransform()->GetPosition();
		Vector3 spos = cam->W2S(pos);
		if (spos.z > 100 /*too far*/ || spos.z <= 0 /*behind*/) {
			if (created)
				continue;

			teleData.erase(tele);

			if (data->text)
				delete[] data->text;

			delete data;
			continue;
		}

		wchar_t* oldText = data->text;

		data->updating = true;

		data->x = spos.x;
		data->y = spos.y;
		data->text = CreateText(tele->GetType(), spos.z, &data->textLen);

		data->updating = false;

		if (oldText)
			delete[] oldText;
		if (created)
			teleData[tele] = data;
	}
}

void ShowLarryExits::OnConnect() {
	Il2CppWrapArray* arr = GameObject::FindObjectsOfType(pocketTele);
	if (!arr)
		return;

	teleportCnt = arr->max_len;
	teleports = new PocketDimTele*[arr->max_len];
	memcpy(teleports, arr->GetArrayPtr(), arr->max_len * sizeof(PocketDimTele*));
}
void ShowLarryExits::OnDisconnect() {
	delete[] teleports;
	teleports = nullptr;

	for (mapType::iterator it = teleData.begin(); it != teleData.end(); it++) {
		TeleData* data = it->second;
		if (!data)
			continue;

		if (data->text)
			delete[] data->text;

		delete data;
	}
	teleData.clear();
}

#pragma region Rendering

static IDWriteTextFormat* m_txtFormat;

bool ShowLarryExits::D2DInit() {
	if (!D2DRenderer::CreateFormat(L"Verdana", 12, &m_txtFormat))
		return false;

	return true;
}
void ShowLarryExits::Render(CustomRenderTarget* rt, UINT w, UINT h) {
	if (!myInst || !myInst->IsActive)
		return;
	if (!teleports)
		return;

	mapType tmp = teleData;
	for (mapType::iterator it = tmp.begin(); it != tmp.end(); it++) {
		TeleData* ptr = it->second;
		if (!ptr)
			continue;

		while (ptr->updating)
			Sleep(1);

		TeleData data = *ptr;
		data.y = h - data.y;

		D2D1_RECT_F box = D2D1::RectF(data.x, data.y, data.x + 100, data.y + 14);
		rt->DrawTextW(data.text, data.textLen, m_txtFormat, box, myInst->exitColor->GetBrush(rt));
	}
}

#pragma endregion
