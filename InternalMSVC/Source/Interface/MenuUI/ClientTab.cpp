#include "../../Source.hpp"

#include "TabBase.hpp"
#include "ClientTab.hpp"

void ClientTab::Init() {
	Name = "Client";
}

void ClientTab::Draw(DRAW_ARGS) {
	static Electrician* elec = FeatureManager::GetFeature<Electrician>();
	static HitSound* hs = FeatureManager::GetFeature<HitSound>();
	static VoiceToggle* vt = FeatureManager::GetFeature<VoiceToggle>();

	if (ImGui::Checkbox("Electrician", &elec->IsActive))
		elec->SetToggle(elec->IsActive);

	MenuUI::AddSpacing();

	if (ImGui::Checkbox("Hit sound", &hs->IsActive))
		hs->SetToggle(hs->IsActive);

	MenuUI::AddSpacing();

	if (ImGui::Checkbox("Voice toggle", &vt->IsActive))
		vt->SetToggle(vt->IsActive);
	ImGui::SameLine();
	ImGui::Dummy(ImVec2(4, 0));
	ImGui::SameLine();
	ImGui::Checkbox("##vcSecond", &vt->secondCheck);
	ImGui::SameLine();
	ImGui::CKeybind(vt->keybind);
	MenuUI::AddSubSpacing();
	ImGui::Checkbox("Disable in spectator", &vt->disableInSpect);
}