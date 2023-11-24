#include "../Source.hpp"

Keybind* menuKey = nullptr;
bool MenuUI::Visible = true;
const char* hitboxes[] = { "Head", "Torso", "Legs" };

void MenuUI::Init() {
	menuKey = Keybind::CreateKeybind("MenuKey", Keybind::Keys::Insert, Keybind::KS_Toggle, true);
	menuKey->LinkTo(&Visible);
}

DWORD windowFlags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoCollapse;
void MenuUI::Render() {
	if (!Visible)
		return;

	ImGui::Begin("Chlapik Cheetos.pop", nullptr, windowFlags);
	ImGui::SetWindowSize(ImVec2(600, 600));

	{
		ImGui::BeginTabBar("#Tabs");

		if (ImGui::BeginTabItem("About")) {
			if (ImGui::CollapsingHeader("Developers")) {
				ImGui::Text("Cypher | AC & UI | discord: wcypher");
				ImGui::Text("GamingMonkey420 | UI & Features | discord: fapboss");
				if (ImGui::Button("Copy invite"))
					ImGui::SetClipboardText("https://discord.gg/FwRSDhh985");
			}

			ImGui::Checkbox("Explorer", &ExplorerUI::Visible);

			ImGui::EndTabItem();
		}

		static bool tmpBool = false;
		static float tmpFlt = 0.1f;
		static int tmpInt = 0;

		if (ImGui::BeginTabItem("Client")) {
			ImGui::Checkbox("Freecam", &tmpBool);

			Electrician* elec = FeatureManager::GetFeature<Electrician>();
			if (ImGui::Checkbox("Electrician", &elec->IsActive)) {
				elec->SetToggle(elec->IsActive);
			}

			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Movement")) {
			ImGui::Checkbox("Infinite Stamina", &tmpBool);
			ImGui::Checkbox("Enable Speed", &tmpBool);
			ImGui::SliderFloat("Speed", &tmpFlt, 0, 20);

			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Combat")) {
			static RecoilReducer* recoil = FeatureManager::GetFeature<RecoilReducer>();
			if (ImGui::Checkbox("Recoil reducer", &recoil->IsActive))
				recoil->SetToggle(recoil->IsActive);
			if (recoil->IsActive) {
				

				if (recoil->noRecoil)
					ImGui::BeginDisabled();
				ImGui::SliderFloat("Reduction", &recoil->reduction, 1.f, 10.f);
				if (recoil->noRecoil)
					ImGui::EndDisabled();

				ImGui::SameLine();
				ImGui::Checkbox("No Recoil", &recoil->noRecoil);
			}

			ImGui::Checkbox("Aimbot", &tmpBool);
			ImGui::SameLine();
			static int hitTmp = 0;
			ImGui::Combo("Hitbox", &hitTmp, hitboxes, 3);
			ImGui::Checkbox("Silent aim", &tmpBool);
			ImGui::SliderInt("FOV", &tmpInt, 0, 180);
			ImGui::Checkbox("Team kill", &tmpBool);
			ImGui::Checkbox("Trigger bot", &tmpBool);
			ImGui::Checkbox("Backtrack", &tmpBool);
			ImGui::SliderFloat("Backtrack", &tmpFlt, 0, 2, "%.3fms");

			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Visuals")) {
			static Ambient* amb = FeatureManager::GetFeature<Ambient>();
			if (ImGui::Checkbox("Ambient", &amb->IsActive))
				amb->SetToggle(amb->IsActive);

			static ShowLarryExits* showle = FeatureManager::GetFeature<ShowLarryExits>();
			if (ImGui::Checkbox("Show exits", &showle->IsActive))
				showle->SetToggle(showle->IsActive);

			static PlayerESP* plrESP = FeatureManager::GetFeature<PlayerESP>();
			if (ImGui::Checkbox("Player ESP", &plrESP->IsActive))
				plrESP->SetToggle(plrESP->IsActive);

			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Audio")) {
			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Debug")) {
			if (ImGui::Button("Clear caches")) {
				Il2CppWrapClass::Dispose();
				HashSet::ClearCache();
			}

			PlayerGetter* pg = FeatureManager::GetFeature<PlayerGetter>();
			if (ImGui::Button("Print peas")) {
				pg->TestFunc();
			}

			ImGui::Checkbox("FM Debug", &FeatureManager::debugMode);

			static ShowLarryExits* showle = FeatureManager::GetFeature<ShowLarryExits>();
			ImGui::Checkbox("ShowLE Debug", &showle->debugMode);

			static PlayerESP* plresp = FeatureManager::GetFeature<PlayerESP>();
			ImGui::Checkbox("PlrESP debug", &plresp->debugMode);

			ImGui::EndTabItem();
		}

		ImGui::EndTabBar();
	}

	ImGui::End();
}