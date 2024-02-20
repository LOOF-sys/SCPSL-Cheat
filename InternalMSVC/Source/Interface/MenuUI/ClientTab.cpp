#include "../../Source.hpp"

#include "TabBase.hpp"
#include "ClientTab.hpp"

void ClientTab::Init() {
	Name = "Client";
}

void ClientTab::Draw(DRAW_ARGS) {
	static Electrician* elec = FeatureManager::GetFeature<Electrician>();
	static HitSound* hs = FeatureManager::GetFeature<HitSound>();

	if (ImGui::Checkbox("Electrician", &elec->IsActive))
		elec->SetToggle(elec->IsActive);

	ImGui::Dummy(ImVec2(0, 4));

	if (ImGui::Checkbox("Hit sound", &hs->IsActive))
		hs->SetToggle(hs->IsActive);
}