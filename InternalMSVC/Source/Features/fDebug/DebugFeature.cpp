#include "../../Source.hpp"

#if !PRODUCTION

#pragma region Types & Definitions

#define PRINT_ADDR(text, ptr) std::cout << text << " 0x" << std::hex << ptr << std::endl

#pragma endregion
#pragma region Variables

static DebugFeature* myInst = nullptr;
static ReferenceHub* myHub = nullptr;
static CharacterController* myChar = nullptr;

#pragma endregion


void DebugFeature::Start() {
	myInst = this;

	CallUpdatePlrs = true;
}
void DebugFeature::Update() {
	if (!Spam || !myHub)
		return;

	/*ItemBase* ib = ItemLoader::GetItemByType(1);
	PRINT_ADDR("Item", ib);
	if (ib) {
		PRINT_ADDR("Item-Cag", (int)ib->GetCategory());
		PRINT_ADDR("Item-Type", ib->GetItemType());
		PRINT_ADDR("Item-Icon", ib->GetIcon());
	}*/
	
	if (!myHub->IsAlive()) {
		myChar = nullptr;
		return;
	}

	if (!myChar)
		myChar = myHub->GetFPM()->GetCharController();
	myChar->SetStepOffset(1.8f);
	std::cout << "Value set" << std::endl;
	std::cout << "New value: " << myChar->GetStepOffset() << std::endl;

	Spam = false;
}
void DebugFeature::UpdateWithPlr(FT_UpdateData plr, bool isLocal) {

}

void DebugFeature::OnConnect() {
	myHub = ReferenceHub::GetLocalHub();
}
void DebugFeature::OnDisconnect() {
	myHub = nullptr;
	myChar = nullptr;
}

#endif // !PRODUCTION