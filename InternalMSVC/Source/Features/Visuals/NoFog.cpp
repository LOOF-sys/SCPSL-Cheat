#include "../../Source.hpp"

static NoFog* myInst = nullptr;
static Il2CppWrapClass* klass = nullptr;
static Il2CppWrapField* instFld = nullptr;

#pragma region Functions

__forceinline void RemoveFog() {
	if (!klass)
		return;
	if (!myInst)
		return;
	if (!myInst->IsActive || !_g->IsConnected)
		return;

	if (!instFld) {
		instFld = klass->GetField(I2CHS("Singleton"));
		if (!instFld) {
			return;
		}
	}

	Component* inst = instFld->GetValueAs<Component*>(nullptr);
	if (!inst) {
		return;
	}

	inst->GetGameObject()->SetActive(false);
}
static void __stdcall OnConfigLoaded() {
	myInst->SetToggle(myInst->IsActive);
}

#pragma endregion


void NoFog::Start() {
	myInst = this;

	Config::AddEntry(hashWideString(L"NoFog"), &IsActive, OnConfigLoaded);

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return;

	Il2CppWrapClass* k = img->GetClass(I2CHS("CustomRendering"), I2CHS("FogController"));
	if (!k)
		return;

	klass = k;
}

void NoFog::OnEnable() {
	RemoveFog();
}
void NoFog::OnDisable() {
	if (!klass || !_g->IsConnected)
		return;

	if (!instFld) {
		instFld = klass->GetField(I2CHS("Singleton"));
		if (!instFld)
			return;
	}

	Component* inst = instFld->GetValueAs<Component*>(nullptr);
	if (!inst)
		return;

	inst->GetGameObject()->SetActive(true);
}

void NoFog::OnConnect() {
	RemoveFog();
}