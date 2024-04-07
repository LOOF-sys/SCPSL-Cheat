#include "../../Source.hpp"

#if !PRODUCTION

#pragma region Types & Definitions



#pragma endregion
#pragma region Variables

static DebugFeature* myInst = nullptr;

static ReferenceHub* myHub = nullptr;
static Inventory* myInv = nullptr;

#pragma endregion


void DebugFeature::Start() {
	myInst = this;
}
void DebugFeature::Update() {
	if (!Spam || !myInv)
		return;

	ItemBase* item = myInv->GetCurrentItem();
	if (!item)
		return;

	FirearmStatus status;
	if (!item->GetFirearmStatus(&status)) {
		std::cout << "Failed to fetch" << std::endl;
		return;
	}

	std::cout << "Ammo: " << (int)status.ammo << std::endl;
}

void DebugFeature::OnConnect() {
	myHub = ReferenceHub::GetLocalHub();
	myInv = myHub->GetInventory();
}
void DebugFeature::OnDisconnect() {
	myHub = nullptr;
}

#endif // !PRODUCTION