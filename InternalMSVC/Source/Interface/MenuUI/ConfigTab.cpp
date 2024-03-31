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

#pragma endregion
#pragma region Variables

static bool m_bPickingFolder = false;
static OperationStatus m_LoadStatus = OperationStatus_None;
static OperationStatus m_SaveStatus = OperationStatus_None;
static OperationStatus m_DeleteStatus = OperationStatus_None;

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

	if (ImGui::Button("Create registry"))
		Config::CreateRegKey();
	MenuUI::AddSubSpacing();
	if (ImGui::Button("Delete registry"))
		Config::DeleteReg();

	MenuUI::AddSpacing();

	size_t dirLen = 0;
	char* str = Config::GetConfigDir(&dirLen);
	
	ImGui::BeginDisabled();
	ImGui::InputText("##dir", str, dirLen);
	ImGui::EndDisabled();
	if (ImGui::IsItemHovered() && dirLen > 0) {
#define TOOLTIP_BORDER_OFFSET 2
		static const ImVec2 voff = ImVec2(0, TOOLTIP_BORDER_OFFSET);
		static const ImVec2 hoff = ImVec2(TOOLTIP_BORDER_OFFSET, 0);

		ImGui::BeginTooltip();
		ImGui::Dummy(voff);

		ImGui::Dummy(hoff);
		ImGui::SameLine();
		ImGui::Text(str);
		ImGui::SameLine();
		ImGui::Dummy(hoff);

		ImGui::Dummy(voff);
		ImGui::EndTooltip();
	}
	ImGui::SameLine();
	ImGui::Dummy(ImVec2(5, 0));
	ImGui::SameLine();
	if (m_bPickingFolder)
		ImGui::BeginDisabled();
	if (ImGui::Button("Set Directory") && !m_bPickingFolder)
		CreateThread(0, 0, (LPTHREAD_START_ROUTINE)PickFolder, 0, 0, 0);
	if (m_bPickingFolder)
		ImGui::EndDisabled();

	MenuUI::AddSpacing();

	// Prob the worst code i have ever written
	// but there ain't really no other way
	if (m_LoadStatus != OperationStatus_None) {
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

	MenuUI::AddSpacing();

	if (ImGui::Button("Load")) {
		if (Config::LoadConfig((char*)"Cecik.zjcfg"))
			SetStatusFor(&m_LoadStatus, OperationStatus_OK);
		else SetStatusFor(&m_LoadStatus, OperationStatus_Error);
	}
	if (ImGui::Button("Save")) {
		if (Config::SaveConfig((char*)"Cecik"))
			SetStatusFor(&m_SaveStatus, OperationStatus_OK);
		else SetStatusFor(&m_SaveStatus, OperationStatus_Error);
	}
	if (ImGui::Button("Delete")) {
		if (Config::DeleteConfig((char*)"Cecik.zjcfg"))
			SetStatusFor(&m_DeleteStatus, OperationStatus_OK);
		else SetStatusFor(&m_DeleteStatus, OperationStatus_Error);
	}

#if !PRODUCTION
	MenuUI::AddSpacing();

	ImGui::Checkbox("DirSet", &Config::IsDirectorySet);
	ImGui::Checkbox("RegSet", &Config::IsRegDirSet);
	ImGui::Checkbox("IsOpen", &Config::IsRegOpened);
#endif // !PRODUCTION
}