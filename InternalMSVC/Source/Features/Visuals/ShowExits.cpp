#include "../../Source.hpp"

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

ShowLarryExits* myInst = nullptr;
Il2CppWrapClass* pocketTele = nullptr;
size_t teleCnt = 0;
PocketDimTele** teleports = nullptr;

void ShowLarryExits::Start() {
	myInst = this;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return;

	pocketTele = img->GetClass(NS_EMPTY, I2CHS("PocketDimensionTeleport"));
	if (!pocketTele)
		logger->Error("PocketTele not found");
}
bool m_bSwitch = false;
void ShowLarryExits::Update() {
	if (!IsActive || !_g->IsConnected()) {
		if (m_bSwitch) {
			logger->Warn("Jsi kokot");

			delete[] teleports;
			teleCnt = 0;

			m_bSwitch = false;
		}

		return;
	}

	if (m_bSwitch)
		return;

	Il2CppWrapArray* arr = GameObject::FindObjectsOfType(pocketTele);
	std::cout << "Got teles: " << arr->max_len << std::endl;

	teleports = arr->GetArrayValues<PocketDimTele*>(&teleCnt);

	m_bSwitch = true;
}

static IDWriteTextFormat* txtFormat = nullptr;
void ShowLarryExits::Render(CustomRenderTarget* rt, UINT width, UINT height) {
	if (!myInst)
		return;

	if (!myInst->IsActive || !teleports)
		return;

	Camera* cam = Camera::GetMain();
	if (!cam)
		return;

	if (!rt->CreateFormat(L"Verdana", 14, &txtFormat)) {
		logger->Error("Failed to create format");
		return;
	}

	for (size_t i = 0; i < teleCnt; i++) {
		PocketDimTele* tele = teleports[i]; //teleports->GetValue(i, nullptr);
		if (!tele) 
			continue;

		if (tele->GetType() == TeleportType::Killer)
			continue;

		// It should not be possible that the component doesn't have a parent transform
		Transform* tr = tele->GetTransform()->GetParent();
		if (!tr)
			continue;

		Renderer* rd = (Renderer*)tr->GetGameObject()->GetComponent(Renderer::GetClass());
		if (!rd) {
			logger->Error("Renderer not found");
			continue;
		}

		/*if (!rd->IsVisible())
			continue;*/

		Vector3 center = rd->GetBounds().m_Center;
		Vector3 spos = cam->W2S(center);

		UINT fh = height - spos.y;
		D2D1_RECT_F box = D2D1::RectF(spos.x, fh, spos.x + 100, fh + 16);
		rt->DrawTextW(L"Exit here!", 11, txtFormat, box, myInst->exitColor->GetBrush(rt));
	}
}

void ShowLarryExits::OnDisable() {
	m_bSwitch = false;
}