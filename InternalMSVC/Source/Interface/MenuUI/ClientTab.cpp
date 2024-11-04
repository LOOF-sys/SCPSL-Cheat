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
	static NegativeBypass* nb = FeatureManager::GetFeature<NegativeBypass>();

	static int numSounds = 0;
	static const char** hitsounds = hs->GetSounds(&numSounds);

	if (!hitsounds)
		hitsounds = hs->GetSounds(&numSounds);

	if (ImGui::Checkbox("Electrician", &elec->IsActive))
		elec->SetToggle(elec->IsActive);

	MenuUI::AddSpacing();

	if (ImGui::Checkbox("Hit sound", &hs->IsActive))
		hs->SetToggle(hs->IsActive);
	if (hitsounds) {
		MenuUI::AddSubSpacing();
		if (ImGui::BeginCombo("Sound", hitsounds[hs->CurrSoundIdx])) {
			ImGui::Dummy(ImVec2(0, 4));

			bool changed = false;
			for (int i = 0; i < numSounds; i++) {
				ImGui::PushID(i);

				bool selected = i == hs->CurrSoundIdx;
				if (ImGui::Selectable(hitsounds[i], selected)) {
					changed = true;
					hs->CurrSoundIdx = i;
				}

				if (selected)
					ImGui::SetItemDefaultFocus();

				ImGui::PopID();
			}

			ImGui::Dummy(ImVec2(0, 4));
			ImGui::EndCombo();

			if (changed)
				ImGui::MarkItemEdited(ImGui::GetCurrentContext()->LastItemData.ID);
		}
	}
	else hs->CurrSoundIdx = 0;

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

	MenuUI::AddSpacing();

	if (ImGui::Checkbox("Negative bypass", &nb->IsActive))
		nb->SetToggle(nb->IsActive);
}