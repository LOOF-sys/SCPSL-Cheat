#include "../Source.hpp"

#include "MenuUI/TabBase.hpp"
#include "MenuUI/AboutTab.hpp"
#include "MenuUI/ClientTab.hpp"
#include "MenuUI/MovementTab.hpp"
#include "MenuUI/CombatTab.hpp"
#include "MenuUI/VisualsTab.hpp"
#include "MenuUI/AudioTab.hpp"
#include "MenuUI/PlayerTab.hpp"
#include "MenuUI/ConfigTab.hpp"

#include "MenuUI/DebugTab.hpp"

#include <stb_image.h>

#pragma region Private defs

#define MARGIN_LEFT 7.f
#define TAB_SIZE_MAX 60.f
#define TAB_SPACING 5.f
#define TOPBAR_HEIGHT 30.f
#define BOTTOM_SPACE 15.f

struct ImageData {
	byte* data;
	int width;
	int height;
};

static Keybind* menuKey = nullptr;
static ImageData* spwico_data = nullptr;
static char* BuildInfo = nullptr;

static ImVec2 wndSize = ImVec2(600, 535);
static DWORD windowFlags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoTitleBar;

static int activeTab = 0;
static std::vector<Tab*> tabs;

#pragma endregion

// Public defs
bool MenuUI::Visible = true;
bool MenuUI::turnOffIcons = false;
ID3D11ShaderResourceView* MenuUI::spwico = nullptr;

__forceinline void AddTab(Tab* t) {
	t->Init();
	tabs.push_back(t);
}

void MenuUI::Init() {
	menuKey = Keybind::CreateKeybind("MenuKey", Keybind::Keys::Insert, Keybind::KS_Toggle, true);
	menuKey->OnStateChangeFunc = DXManager::MakeOverlayClickable;
	menuKey->LinkTo(&Visible);
	DXManager::MakeOverlayClickable(true);

	AddTab(new AboutTab());
	AddTab(new ClientTab());
	AddTab(new MovementTab());
	AddTab(new CombatTab());
	AddTab(new VisualsTab());
	AddTab(new AudioTab());
	//AddTab(new PlayerTab());
	AddTab(new ConfigTab());

#if !PRODUCTION
	AddTab(new DebugTab());
#endif

	// Build info
	{
#if !PRODUCTION
		std::string verinfo = "Debug ";
#else
		std::string verinfo = "Release ";
#endif

		const char* build = {
			#include "../build.h"
		};

		// Version
		verinfo += VERSION_WITHOUT_BUILD;
		verinfo += ".";
		verinfo += build;

		// Build description
		verinfo += " built on ";
		verinfo += std::string(__DATE__);
		verinfo += "/";
		verinfo += std::string(__TIME__);
		
		size_t size = verinfo.size() + 1;
		BuildInfo = (char*)malloc(size);
		if (!BuildInfo) {
			BuildInfo = (char*)VERSION_WITHOUT_BUILD;
			goto SKIP_BUILDINFO;
		}

		memset(BuildInfo, 0, size);
		memcpy(BuildInfo, verinfo.c_str(), size - 1);
	}

	SKIP_BUILDINFO:
	// Load images
	{
		ResourceFolder* images = bundler->GetFolder("Images");

		// spwico (Stream Proof Icon)
		/* {
			ResourceFile* icon = images->GetFile("spwico.png");

			int iw, ih;
			byte* idata = stbi_load_from_memory(
				icon->Data, 
				icon->Size, 
				&iw, 
				&ih, 
				nullptr, 
				4
			);
			if (idata) {
				spwico_data = new ImageData();
				spwico_data->data = idata;
				spwico_data->width = iw;
				spwico_data->height = ih;
			}
		}*/
	}
}
void MenuUI::D3DInit(HWND hwnd, ID3D11Device* device, ID3D11DeviceContext* ctx) {
	if (spwico_data) {
		D3D11_TEXTURE2D_DESC desc{ 0 };
		desc.Width = spwico_data->width;
		desc.Height = spwico_data->height;
		desc.MipLevels = 1;
		desc.ArraySize = 1;
		desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		desc.SampleDesc.Count = 1;
		desc.Usage = D3D11_USAGE_DEFAULT;
		desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
		desc.CPUAccessFlags = 0;

		ID3D11Texture2D* tex = nullptr;
		D3D11_SUBRESOURCE_DATA sub;
		sub.pSysMem = spwico_data->data;
		sub.SysMemPitch = desc.Width * 4;
		sub.SysMemSlicePitch = 0;
		device->CreateTexture2D(&desc, &sub, &tex);
		if (!tex) {
			stbi_image_free(spwico_data->data);
			delete spwico_data;
			spwico_data = nullptr;

			goto EXIT_SPW;
		}

		D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
		ZeroMemory(&srvDesc, sizeof(srvDesc));
		srvDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
		srvDesc.Texture2D.MipLevels = desc.MipLevels;
		srvDesc.Texture2D.MostDetailedMip = 0;
		device->CreateShaderResourceView(tex, &srvDesc, &spwico);
		tex->Release();

		stbi_image_free(spwico_data->data);
		delete spwico_data;
		spwico_data = nullptr;
	}
EXIT_SPW:

	return;
}
void MenuUI::Render() {
	if (!Visible)
		return;

	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
	ImGui::Begin(__TIME__, nullptr, windowFlags);
	ImGui::SetWindowSize(wndSize);

	auto draw = ImGui::GetWindowDrawList();
	ImGuiIO& io = ImGui::GetIO();
	ImGuiStyle& style = ImGui::GetStyle();
	ImVec2 pos = ImGui::GetWindowPos();
	ImVec2 size = ImGui::GetWindowSize();

	draw->AddLine(ImVec2(pos.x, pos.y + size.y - BOTTOM_SPACE), ImVec2(pos.x + size.x, pos.y + size.y - BOTTOM_SPACE), IM_COL32(70, 70, 70, 255));
	draw->AddText(ImVec2(pos.x + style.ScrollbarSize, pos.y + size.y - BOTTOM_SPACE), IM_COL32(255, 255, 255, 255), "Chlapik for SCP:SL");

	static float infoWidth = ImGui::CalcTextSize(BuildInfo).x;
	draw->AddText(ImVec2((pos.x + size.x) - (infoWidth + style.ScrollbarSize), pos.y + size.y - BOTTOM_SPACE), IM_COL32(255, 255, 255, 255), BuildInfo);

	// Side bar
	{
		static ImVec2 btnSize = ImVec2(TAB_SIZE_MAX, TAB_SIZE_MAX);
		float height = (ImGui::GetWindowContentRegionMax().y - ImGui::GetWindowContentRegionMin().y) - BOTTOM_SPACE;

		size_t tabCnt = tabs.size();
		float ysize = tabCnt * TAB_SIZE_MAX + TAB_SPACING * (tabCnt - 1);
		float freeSpace = height - ysize;

		ImGui::Dummy(ImVec2(MARGIN_LEFT, 0));
		ImGui::SameLine();
		ImGui::BeginChild("##tabs", ImVec2(TAB_SIZE_MAX + style.ScrollbarSize, height));

		//std::cout << "FS: " << freeSpace << std::endl;
		ImGui::Dummy(ImVec2(TAB_SIZE_MAX, freeSpace / 2));

		for (size_t i = 0; i < tabCnt; i++) {
			Tab* tab = tabs.at(i);
			bool isActive = activeTab == i;

			if (isActive)
				ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(RGBAToNormal(50, 50, 50, 255)));

			if (ImGui::Button(tab->Name, btnSize))
				activeTab = i;

			if (isActive)
				ImGui::PopStyleColor();

			if (i != (tabCnt - 1))
				ImGui::Dummy(ImVec2(0, TAB_SPACING));
		}

		ImGui::EndChild();

		draw->AddLine(ImVec2(pos.x + MARGIN_LEFT + TAB_SIZE_MAX + style.ScrollbarSize, pos.y + 5), ImVec2(pos.x + MARGIN_LEFT + TAB_SIZE_MAX + style.ScrollbarSize, pos.y + height - 5), IM_COL32(70, 70, 70, 255));
	}

	ImGui::SameLine();
	ImGui::Dummy(ImVec2(style.ScrollbarSize, 0));
	ImGui::SameLine();

	// Main content
	{
		ImGui::BeginGroup();

		float sidebarSize = TAB_SIZE_MAX + style.ScrollbarSize * 2 + 1 + MARGIN_LEFT;

		// Top bar
		{
			ImGui::BeginChild("##top", ImVec2(size.x - sidebarSize, TOPBAR_HEIGHT + style.ScrollbarSize), true, ImGuiWindowFlags_HorizontalScrollbar);

			static float middle = TOPBAR_HEIGHT - TOPBAR_HEIGHT * (TOPBAR_HEIGHT / (io.Fonts[0].TexHeight / 2.f + TOPBAR_HEIGHT / 2));
			//std::cout << "M: " << TOPBAR_HEIGHT - TOPBAR_HEIGHT * (TOPBAR_HEIGHT / middle) << std::endl;

			ImGui::Dummy(ImVec2(0, middle - 1));
			ImGui::Dummy(ImVec2(5, 0));

			ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0, 0, 0, 1));
			ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(RGBAToNormal(75, 156, 70, 255)));
			ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(RGBAToNormal(30, 230, 18, 255)));
			ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(RGBAToNormal(72, 255, 61, 255)));

			Tab* tab = tabs.at(activeTab);
			if (!tab->subTabsCnt) {
				ImGui::SameLine();
				ImGui::Button(tab->Name);
			}
			else {
				for (size_t i = 0; i < tab->subTabsCnt; i++) {
					ImGui::SameLine();

					const char* stab = tab->subTabs[i];
					bool isActive = tab->selectedTab == i;

					if (isActive)
						ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(RGBAToNormal(173, 255, 168, 255)));

					if (ImGui::Button(stab))
						tab->selectedTab = i;

					if (isActive)
						ImGui::PopStyleColor();

					ImGui::SameLine();
					ImGui::Dummy(ImVec2(5, 0));
				}
			}

			ImGui::PopStyleColor(4);
			ImGui::EndChild();

			draw->AddRectFilled(ImVec2(pos.x + (sidebarSize - (style.ScrollbarSize)), pos.y + style.WindowBorderSize), ImVec2(pos.x + (size.x - style.WindowBorderSize), pos.y + TOPBAR_HEIGHT + style.ScrollbarSize), IM_COL32(0, 0, 0, 255), style.WindowRounding);
			draw->AddLine(ImVec2(pos.x + (sidebarSize - style.ScrollbarSize) + 5, pos.y + TOPBAR_HEIGHT + style.ScrollbarSize), ImVec2(pos.x + sidebarSize + (size.x - sidebarSize - 5) - style.WindowBorderSize * 2, pos.y + TOPBAR_HEIGHT + style.ScrollbarSize), IM_COL32(70, 70, 70, 255));
		}

		float topbarSize = TOPBAR_HEIGHT + style.ScrollbarSize * 2 + 1;

		ImGui::Dummy(ImVec2(0, style.ScrollbarSize));

		// Content
		{
			ImVec2 contentSize = ImVec2(size.x - sidebarSize, size.y - (topbarSize + BOTTOM_SPACE));
			ImGui::BeginChild("##main", contentSize, true);

			ImGui::Dummy(ImVec2(0, 3));
			ImGui::Dummy(ImVec2(5, 0));
			ImGui::SameLine();
			ImGui::BeginGroup();

			//draw->AddRectFilled(ImVec2(pos.x + (sidebarSize - style.ScrollbarSize), pos.y + (topbarSize - style.ScrollbarSize)), ImVec2(pos.x + (size.x - style.WindowBorderSize), pos.y + (size.y - BOTTOM_SPACE)), IM_COL32(120, 120, 120, 255), style.WindowRounding);

			Tab* tab = tabs.at(activeTab);
			tab->Draw(draw, pos, size, contentSize);

			ImGui::EndGroup();
			ImGui::EndChild();
		}

		ImGui::EndGroup();
	}

	ImGui::End();
	ImGui::PopStyleVar();
}

void MenuUI::AddStreamProofWarn(const ImVec2 offset) {
	ImGui::BeginGroup();

	if (spwico && !turnOffIcons) {
		ImGui::Dummy(offset);
		ImGui::Image(spwico, ImVec2(30, 15));
	}
	else {
		ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(RGBAToNormal(250, 220, 0, 255)));
		ImGui::Text("Warning");
		ImGui::PopStyleColor();
	}

	if (ImGui::IsItemHovered()) {
#define TOOLTIP_BORDER_OFFSET 2
		static const ImVec2 voff = ImVec2(0, TOOLTIP_BORDER_OFFSET);
		static const ImVec2 hoff = ImVec2(TOOLTIP_BORDER_OFFSET, 0);

		ImGui::BeginTooltip();
		ImGui::Dummy(voff);

		ImGui::Dummy(hoff);
		ImGui::SameLine();
		ImGui::Text("Visible with stream proof!");
		ImGui::SameLine();
		ImGui::Dummy(hoff);

		ImGui::Dummy(voff);
		ImGui::EndTooltip();
	}

	ImGui::EndGroup();
	ImGui::SameLine();
	ImGui::Dummy(ImVec2(5, 0));
	ImGui::SameLine();
}