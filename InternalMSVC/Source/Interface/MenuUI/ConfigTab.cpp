#include "../../Source.hpp"

#include "TabBase.hpp"
#include "ConfigTab.hpp"

#include <ShObjIdl.h>

#pragma region Types & Denitions

enum OperationStatus {
	OperationStatus_None,
	OperationStatus_OK,
	OperationStatus_Error
};

#define MAX_CFG_NAME 32

#pragma endregion
#pragma region Variables

static bool m_bPickingFolder = false;
static OperationStatus m_LoadStatus = OperationStatus_None;
static OperationStatus m_SaveStatus = OperationStatus_None;
static OperationStatus m_DeleteStatus = OperationStatus_None;

static char* cfgNameBuffer = nullptr;
static char* selectedCfg = nullptr;
static int currentCfgIdx = 0;

static int m_iLastSelected = 0; // 0 - None, 1 - Text, 2 - List

#pragma endregion
#pragma region Functions

void PickFolder() {
	m_bPickingFolder = true;

	IFileDialog* pfd;
	if (SUCCEEDED(CoCreateInstance(CLSID_FileOpenDialog, 0, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&pfd)))) {
		DWORD opts;
		if (SUCCEEDED(pfd->GetOptions(&opts)))
			pfd->SetOptions(opts | FOS_PICKFOLDERS);

		if (SUCCEEDED(pfd->Show(0))) {
			IShellItem* item;
			if (SUCCEEDED(pfd->GetResult(&item))) {
				wchar_t* path = nullptr;
				if (FAILED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)))
					MessageBoxA(0, "Failed to get folder", "", MB_OK | MB_ICONERROR);
				else Config::SetConfigDir(path);

				item->Release();
			}
		}

		pfd->Release();
	}

	m_bPickingFolder = false;
}
__forceinline void SetStatusFor(OperationStatus* status, OperationStatus nstat) {
	m_LoadStatus = OperationStatus_None;
	m_SaveStatus = OperationStatus_None;
	m_DeleteStatus = OperationStatus_None;

	*status = nstat;
}

#pragma endregion


void ConfigTab::Init() {
	Name = "Config";

	cfgNameBuffer = new char[MAX_CFG_NAME];
	memset(cfgNameBuffer, 0, MAX_CFG_NAME);
}

void ConfigTab::Draw(DRAW_ARGS) {
	if (!Config::IsDirectorySet) {
		ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(RGBAToNormal(255, 10, 10, 255)));
		ImGui::Text("Config directory not set!");
		ImGui::PopStyleColor();

		MenuUI::AddSpacing();
	}
	else if (!Config::IsRegDirSet) {
		ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(RGBAToNormal(250, 220, 0, 255)));
		ImGui::Text("Warning: Config directory is not set in registry");
		ImGui::Text("Warning: SETTING IT MIGHT BE A SECURITY RISK!");
		ImGui::PopStyleColor();

		MenuUI::AddSpacing();
	}

	ImGuiStyle& style = ImGui::GetStyle();
	ImGuiWindow* wnd = ImGui::GetCurrentWindow();

	// Set directory section
	{
		size_t dirLen = 0;
		char* str = Config::GetConfigDir(&dirLen);
		static bool pulledCfgs = false;
		if (!pulledCfgs) {
			Config::RefreshConfigs();
			pulledCfgs = true;
		}

		ImGui::BeginDisabled();
		ImGui::InputText("##dir", str, dirLen);
		ImGui::EndDisabled();
		ImGui::SameLine();
		ImGui::Dummy(ImVec2(5, 0));
		ImGui::SameLine();
		if (m_bPickingFolder)
			ImGui::BeginDisabled();
		if (ImGui::Button("Set Directory") && !m_bPickingFolder)
			CreateThread(0, 0, (LPTHREAD_START_ROUTINE)PickFolder, 0, 0, 0);
		if (m_bPickingFolder)
			ImGui::EndDisabled();
	}

	MenuUI::AddSpacing();

	// Config list
	{
		size_t clen = 0;
		char*** pcfgs = Config::GetConfigs(&clen);
		char** cfgs = nullptr;
		if (pcfgs)
			cfgs = *pcfgs;

		float lineheight = ImGui::GetTextLineHeightWithSpacing() + 2;
		bool val_changed = false;
		if (ImGui::BeginListBox("##cfgs", ImVec2(csize.x - 15, 15 * lineheight))) {
			ImGuiListClipper clipper;
			clipper.Begin(clen, lineheight);

			while (clipper.Step()) {
				if (!cfgs || clen <= 0)
					break;

				for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; i++) {
					ImGui::PushID(i);

					const bool selected = (i == currentCfgIdx);
					if (ImGui::Selectable(cfgs[i], selected, 0, ImVec2(0, lineheight))) {
						currentCfgIdx = i;
						selectedCfg = cfgs[i];
						m_iLastSelected = 2;

						Callbacks::ImGuiInteraction = true;
						val_changed = true;
					}
					if (selected)
						ImGui::SetItemDefaultFocus();

					ImGui::PopID();
				}
			}

			ImGui::EndListBox();
		}

		MenuUI::AddSubSpacing();

		bool changed = ImGui::InputTextWithHint("##cfgname", "Config name", cfgNameBuffer, MAX_CFG_NAME);
		if (changed || (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))) {
			m_iLastSelected = 1;
			Callbacks::ImGuiInteraction = true;
		}
	}

	// Status of config action
	{
		// Prob the worst code i have ever written
		// but there ain't really no other way
		if (m_LoadStatus != OperationStatus_None) {
			MenuUI::AddSpacing();

			if (m_LoadStatus == OperationStatus_OK) {
				ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(RGBAToNormal(10, 255, 10, 255)));
				ImGui::Text("Successfully loaded config");
			}
			else {
				ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(RGBAToNormal(255, 10, 10, 255)));
				ImGui::Text("Failed to load config");
			}

			ImGui::PopStyleColor();
		}
		else if (m_SaveStatus != OperationStatus_None) {
			MenuUI::AddSpacing();

			if (m_SaveStatus == OperationStatus_OK) {
				ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(RGBAToNormal(10, 255, 10, 255)));
				ImGui::Text("Successfully saved config");
			}
			else {
				ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(RGBAToNormal(255, 10, 10, 255)));
				ImGui::Text("Failed to save config");
			}

			ImGui::PopStyleColor();
		}
		else if (m_DeleteStatus != OperationStatus_None) {
			MenuUI::AddSpacing();

			if (m_DeleteStatus == OperationStatus_OK) {
				ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(RGBAToNormal(10, 255, 10, 255)));
				ImGui::Text("Successfully deleted config");
			}
			else {
				ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(RGBAToNormal(255, 10, 10, 255)));
				ImGui::Text("Failed to delete config");
			}

			ImGui::PopStyleColor();
		}
	}

	MenuUI::AddSpacing();

	// Config actions
	{
		ImVec2 bsize = ImGui::CalcButtonSize("Load");
		bsize.x += ImGui::CalcButtonSize("Save").x;
		bsize.x += ImGui::CalcButtonSize("Delete").x;
		bsize.x += ImGui::CalcButtonSize("Refresh").x;
		bsize.x += 40 * 3;

		wnd->DC.CursorPos.x += (csize.x - 15) / 2;
		wnd->DC.CursorPos.x -= bsize.x / 2;

		ImGui::BeginGroup();
		if (ImGui::Button("Load")) {
			if (Config::LoadConfig(selectedCfg))
				SetStatusFor(&m_LoadStatus, OperationStatus_OK);
			else SetStatusFor(&m_LoadStatus, OperationStatus_Error);
		}

		ImGui::SameLine();
		ImGui::Dummy(ImVec2(40, 0));
		ImGui::SameLine();

		if (ImGui::Button("Save")) {
			char* p = nullptr;
			if (m_iLastSelected == 1)
				p = cfgNameBuffer;
			else if (m_iLastSelected == 2)
				p = selectedCfg;

			if (Config::SaveConfig(p, m_iLastSelected == 1))
				SetStatusFor(&m_SaveStatus, OperationStatus_OK);
			else SetStatusFor(&m_SaveStatus, OperationStatus_Error);

			Config::RefreshConfigs();
		}

		ImGui::SameLine();
		ImGui::Dummy(ImVec2(40, 0));
		ImGui::SameLine();

		if (ImGui::Button("Delete")) {
			if (Config::DeleteConfig(selectedCfg))
				SetStatusFor(&m_DeleteStatus, OperationStatus_OK);
			else SetStatusFor(&m_DeleteStatus, OperationStatus_Error);

			Config::RefreshConfigs();
		}

		ImGui::SameLine();
		ImGui::Dummy(ImVec2(40, 0));
		ImGui::SameLine();

		if (ImGui::Button("Refresh")) {
			selectedCfg = nullptr;
			currentCfgIdx = 0;

			Config::RefreshConfigs();
		}

		ImGui::EndGroup();
	}

	MenuUI::AddSpacing();

	// Registry actions
	{
		ImGui::BeginGroupbox();

		ImGui::Dummy(ImVec2(0, 5));

		ImGui::Dummy(ImVec2(5, 0));
		ImGui::SameLine();
		if (ImGui::Button("Create registry"))
			Config::CreateRegKey();
		ImGui::SameLine();
		ImGui::Dummy(ImVec2(5, 0));

		ImGui::Dummy(ImVec2(0, 2));

		ImGui::Dummy(ImVec2(5, 0));
		ImGui::SameLine();
		if (ImGui::Button("Delete registry"))
			Config::DeleteReg();
		ImGui::SameLine();
		ImGui::Dummy(ImVec2(5, 0));

		ImGui::Dummy(ImVec2(0, 5));

		ImGui::EndGroupbox("Registry");
	}

#if !PRODUCTION
	MenuUI::AddSpacing();

	ImGui::Checkbox("DirSet", &Config::IsDirectorySet);
	ImGui::Checkbox("RegSet", &Config::IsRegDirSet);
	ImGui::Checkbox("IsOpen", &Config::IsRegOpened);
#endif // !PRODUCTION
}