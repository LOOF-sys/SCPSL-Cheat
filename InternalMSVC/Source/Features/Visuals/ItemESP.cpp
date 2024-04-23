#include "../../Source.hpp"

#pragma region Types & Definitions

#define SIZEBUFFER_SIZE 32

#pragma endregion
#pragma region Variables

static ItemESP* myInst = nullptr;

static char* sizeBuffer = nullptr;

static IDWriteTextFormat* m_txtFormat = nullptr;

#pragma endregion
#pragma region Functions

static wchar_t* CreateItemText(Il2CppWrapString* itemName, uint32_t distance, uint32_t* len) {
	return nullptr;
}

#pragma endregion


void ItemESP::Start() {
	myInst = this;
	sizeBuffer = (char*)malloc(SIZEBUFFER_SIZE);

	Config::AddEntry(hashWideString(L"ItemESP"), &IsActive);
}
void ItemESP::Update() {

}
void ItemESP::OnDisconnect() {

}
void ItemESP::OnDisable() {

}

#pragma region Rendering

bool ItemESP::D2DInit() {
	return true;
}

void ItemESP::Render(CustomRenderTarget* rt, UINT w, UINT h) {

}

void ItemESP::RTDestroy() {
	if (espColor)
		espColor->InvalidateBrushes();
}
void ItemESP::D2DDestroy() {
	OnDisable();
}

#pragma endregion
