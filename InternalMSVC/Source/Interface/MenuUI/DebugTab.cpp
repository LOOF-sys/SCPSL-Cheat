#include "../../Source.hpp"

#include "TabBase.hpp"
#include "DebugTab.hpp"

#if !PRODUCTION

static DebugFeature* df = nullptr;

void DebugTab::Init() {
	Name = "Debug";

	df = FeatureManager::GetFeature<DebugFeature>();
}

void DebugTab::Draw(DRAW_ARGS) {
	if (ImGui::Button("Attach"))
		i2c_ctx->Attach();
	if (ImGui::Button("Clear caches")) {
		Il2CppWrapClass::Dispose();
		HashSet::ClearCache();
	}

	MenuUI::AddSpacing();

	ImGui::Checkbox("FM Debug", &FeatureManager::debugMode);
	MenuUI::AddSubSpacing();
	ImGui::Checkbox("AM Debug", &AudioManager::debugMode);

	MenuUI::AddSpacing();

	static Aimbot* aim = FeatureManager::GetFeature<Aimbot>();
	ImGui::Checkbox("Aim debug", &aim->debugMode);
	MenuUI::AddSubSpacing();
	ImGui::SliderFloat("Len", &aim->angleLen, 1, 50);

	MenuUI::AddSpacing();

	ImGui::Checkbox("Turn off icons", &MenuUI::turnOffIcons);

	MenuUI::AddSpacing();

	ImGui::SliderFloat("Offset", &df->StepOffset, 0, 1000.f);
	ImGui::Checkbox("Set offset", &df->Spam);

	MenuUI::AddSpacing();

	ImGui::Text("Connected: %s", _g->IsConnected ? "Yes" : "No");
}

#endif