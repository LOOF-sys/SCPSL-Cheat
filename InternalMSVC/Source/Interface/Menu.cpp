#include "../Source.hpp"

Keybind* menuKey = nullptr;
bool MenuUI::Visible = true;
const char* hitboxes[] = { "Body", "Limb", "Head" };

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

			ImGui::Checkbox("Menu", &Visible);
			ImGui::Checkbox("Explorer", &ExplorerUI::Visible);

			ImGui::EndTabItem();
		}

		static bool tmpBool = false;
		static float tmpFlt = 0.1f;
		static int tmpInt = 0;

		if (ImGui::BeginTabItem("Client")) {
			static Electrician* elec = FeatureManager::GetFeature<Electrician>();
			if (ImGui::Checkbox("Electrician", &elec->IsActive)) {
				elec->SetToggle(elec->IsActive);
			}

			static HitSound* hs = FeatureManager::GetFeature<HitSound>();
			ImGui::Checkbox("Hit sound", &hs->IsActive);

			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Movement")) {
			ImGui::Checkbox("Infinite Stamina", &tmpBool);
			ImGui::Checkbox("Enable Speed", &tmpBool);
			ImGui::SliderFloat("Speed", &tmpFlt, 0, 20);

			static Noclip* noclip = FeatureManager::GetFeature<Noclip>();
			ImGui::Checkbox("Noclip", &noclip->IsActive);
			ImGui::SameLine();
			ImGui::CKeybind(noclip->keybind);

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

			static Aimbot* aimbot = FeatureManager::GetFeature<Aimbot>();
			ImGui::Checkbox("Aimbot", &aimbot->IsActive);
			ImGui::SameLine();
			ImGui::CKeybind(aimbot->aimbotKey);

			ImGui::Combo("Hitbox", (int*)&aimbot->hitbox, hitboxes, 3);
			ImGui::SliderFloat("Point scale", &tmpFlt, 0, 1, "%.2f");
			ImGui::Checkbox("D-Class as team", &aimbot->dclassAsTeammate);
			ImGui::Checkbox("Team kill", &aimbot->friendlyFire);

			ImGui::BeginDisabled();
			ImGui::Checkbox("Silent aim", &aimbot->silentAim);
			ImGui::EndDisabled();

			ImGui::SliderInt("FOV", &aimbot->aimbotFOV, 0, 90);
			ImGui::SameLine();
			if (ImGui::ColorEdit3("##fov", &aimbot->fovColor->r, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel))
				aimbot->fovColor->UpdateBrushes();
			ImGui::SameLine();
			if (ImGui::ColorEdit3("##fovselected", &aimbot->fovSelectedColor->r, ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel))
				aimbot->fovSelectedColor->UpdateBrushes();

			/* Commented out until we actually add it
			* Reason: when we publish the video we dont want NW to find out we found it
			ImGui::Checkbox("Backtrack", &tmpBool);
			ImGui::SliderFloat("Backtrack", &tmpFlt, 0, 2, "%.3fms");
			*/

			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Visuals")) {
			ImGui::LabelText("##panic", "Panic Button");
			ImGui::SameLine();
			ImGui::CKeybind(Hooks::panic);

			static Ambient* amb = FeatureManager::GetFeature<Ambient>();
			if (ImGui::Checkbox("Ambient", &amb->IsActive))
				amb->SetToggle(amb->IsActive);
			ImGui::SameLine();
			ImGui::CKeybind(amb->keybind);

			static NoFog* fog = FeatureManager::GetFeature<NoFog>();
			if (ImGui::Checkbox("No Fog", &fog->IsActive))
				fog->SetToggle(fog->IsActive);

			/*static ShowLarryExits* showle = FeatureManager::GetFeature<ShowLarryExits>();
			if (ImGui::Checkbox("Show exits", &showle->IsActive))
				showle->SetToggle(showle->IsActive);*/

			static PlayerESP* plrESP = FeatureManager::GetFeature<PlayerESP>();
			if (ImGui::Checkbox("Player ESP", &plrESP->IsActive))
				plrESP->SetToggle(plrESP->IsActive);

			static PlayerList* plrList = FeatureManager::GetFeature<PlayerList>();
			ImGui::Checkbox("Player list", &plrList->IsActive);
			if (plrList->IsActive) {
				ImGui::Spacing();
				ImGui::Checkbox("Anti-FilmMaker", &plrList->antiFilmMaker);
			}

			ImGui::Checkbox("Feature View", &FeatureView::Visible);
			ImGui::Checkbox("Show audio features", &FeatureView::ShowAudio);

			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Audio")) {
			static MPFuckery* fuckery = AudioManager::GetFeature<MPFuckery>();
			ImGui::Checkbox("Mic Distortion", &fuckery->IsActive);
			ImGui::SliderFloat("Distortion", &fuckery->Multiplier, 1, 20);

			static MicFakecrash* fakec = AudioManager::GetFeature<MicFakecrash>();
			ImGui::Checkbox("Fake crash", &fakec->IsActive);
			ImGui::SameLine();
			ImGui::CKeybind(fakec->activateKey);

			if (ImGui::SliderInt("Buffer count", &fakec->buffersCnt, 1, 100)) {
				fakec->Clear();
			}

			/*static ShitMic* smic = AudioManager::GetFeature<ShitMic>();
			ImGui::Checkbox("Shit Mic", &smic->IsActive);
			ImGui::SliderInt("Bits", &smic->bits, 1, 16);*/

			ImGui::EndTabItem();
		}

		if (ImGui::BeginTabItem("Players")) {


			ImGui::EndTabItem();
		}

#if !PRODUCTION
		if (ImGui::BeginTabItem("Debug")) {
			if (ImGui::Button("Clear caches")) {
				Il2CppWrapClass::Dispose();
				HashSet::ClearCache();
			}

			ImGui::Checkbox("FM Debug", &FeatureManager::debugMode);
			ImGui::Checkbox("AM Debug", &AudioManager::debugMode);

			static Aimbot* plresp = FeatureManager::GetFeature<Aimbot>();
			ImGui::Checkbox("Aim debug", &plresp->debugMode);
			ImGui::SliderFloat("Len", &plresp->angleLen, 1, 50);

			ImGui::EndTabItem();
		}
#endif // !PRODUCTION

		ImGui::EndTabBar();
	}

	ImGui::End();
}