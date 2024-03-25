#include "../../Source.hpp"

#include "TabBase.hpp"
#include "DebugTab.hpp"

#if !PRODUCTION

void DebugTab::Init() {
	Name = "Debug";
}

void DebugTab::Draw(DRAW_ARGS) {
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
}

#endif