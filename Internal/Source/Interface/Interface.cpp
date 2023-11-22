#include "imgui/imgui.h"
#include "imgui/imgui_internal.h"
#include "imgui/imgui_impl_dx11.h"
#include "imgui/imgui_impl_win32.h"
#include "..\Source.hpp"
#include "..\Functions\Functions.hpp"
#include "..\Offsets\Offsets.hpp"
#include "..\GameAssembly\GameAssembly.hpp"
#include "minhook/MinHook.h"
#include "Explorer.hpp"

#define __exp__ 1 // is experimental build (for distrobution)
#define __secure__ 1 // is secure build (pre-updated security or A-C bypass method)
#define __insecure__ 0 // build is not secure (low profile has been removed or A-C updated and not tested)

#if (DEBUG_MODE)
#define AlertDebugger(Text) Functions::ThrowDebugException(Text, 0);
#define AlertDebuggerInDepth(Text, ExtraInfo) Functions::ThrowDebugException(Text, ExtraInfo)
#define DisplayDebugInfo(Text) Functions::DebugInformation(Text);
#else
#define AlertDebugger(Text) 
#define AlertDebuggerInDepth(Text, ExtraInfo)
#endif
using namespace Explorer;

// directx globals
ID3D11Device* GDevice = nullptr;
ID3D11DeviceContext* GDeviceContext = nullptr;
IDXGISwapChain* GSwapChain = nullptr;
ID3D11RenderTargetView* GMainRenderTargetView = nullptr;
WNDPROC OldWindowProcedure = {};
UINT GResizeWidth = 0;
UINT GResizeHeight = 0;
HWND Window = {};
bool Initalized = false;

// function imports
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
        return true;
    return CallWindowProcA(OldWindowProcedure, hWnd, msg, wParam, lParam);
}

/* Cheat Globals */

// ImGui Sections
bool ClientSection = false;
bool CombatSection = false;
bool ESPSection = false;
bool AudioSection = false;
bool DebugSection = false;
bool Test = false;

// client globals
bool AutoSprint = false;
bool FullBright = false;
bool FreeCam = false;
bool ClientGodmode = false;
bool Noclip = false;
bool InfiniteStamina = false;
bool MovementSpeedHookEnabled = false;
bool NoFlashbangEffect = false;
float MovementSpeed = 0;

// combat globals
bool Aimbot = false;
bool TeamKill = false;
bool Triggerbot = false;
bool SilentAim = false;
bool ReducedRecoil = false;
uint64_t RecoilAmount = 0;
AIMING_AT AimFor = AIMING_AT_RANDOM;

// esp globals
bool ESPEnabled = false;
ESP_SETTINGS EspSettings = {};

// debug globals
bool ExplorerEnabled = false;
std::vector<std::string> Logs = {};

// defaults
char DiscordInvite[] = "https://discord.gg/FwRSDhh985";
std::vector<TEXT_LABEL> TextLabels = {};
std::vector<TEXT_LABEL> Properties = {};
PTREE_NODE CurrentHost = {};
PTREE_NODE SubTree = {};

namespace Interface
{
    void Log(std::string Output)
    {
        return Logs.push_back(Output);
    }

    void BuildInformation()
    {
#if (!__exp__ && __secure__ && !__insecure__)
        ImGui::Text("Build:"); ImGui::SameLine();
        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(0, 255, 0, 255)); // green
        ImGui::Text("Secure");
        ImGui::PopStyleColor();
#elif (__exp__ && __secure__ && !__insecure__)
        ImGui::Text("Build:"); ImGui::SameLine();
        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(150, 255, 0, 255)); // light green
        ImGui::Text("Secure Experimental");
        ImGui::PopStyleColor();
#elif (__exp__ && __insecure__ && !__secure__)
        ImGui::Text("Build:"); ImGui::SameLine();
        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 0, 0, 255)); // red
        ImGui::Text("Insecure Experimental");
        ImGui::PopStyleColor();
#elif (!__exp__ && __insecure__ && !__secure__)
        ImGui::Text("Build:"); ImGui::SameLine();
        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 150, 0, 255)); // orange
        ImGui::Text("Insecure");
        ImGui::PopStyleColor();
#elif (__exp__ && !__insecure__ && !__secure__)
        ImGui::Text("Build:"); ImGui::SameLine();
        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(255, 255, 0, 255)); // yellow
        ImGui::Text("Experimental");
        ImGui::PopStyleColor();
#else
        ImGui::Text("Build:"); ImGui::SameLine();
        ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(0, 255, 0, 255)); // green
        ImGui::Text("Release");
        ImGui::PopStyleColor();
#endif
    }

    // function called inside the hook for IDXGISwapChain::Present
	void RenderInterface(IDXGISwapChain* This)
	{
        if (!Initalized)
        {
            if (!SUCCEEDED(This->GetDevice(__uuidof(ID3D11Device), (void**)&GDevice)))
            {
                std::cout << "No device is initalized" << std::endl;
                AlertDebugger("No device is initalized");
                return;
            }
            GDevice->GetImmediateContext(&GDeviceContext);

            DXGI_SWAP_CHAIN_DESC SwapChainDescriptor = {};
            This->GetDesc(&SwapChainDescriptor);
            Window = SwapChainDescriptor.OutputWindow;

            ID3D11Texture2D* Textures = {};
            This->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&Textures);
            GDevice->CreateRenderTargetView(Textures, NULL, &GMainRenderTargetView);
            Textures->Release();

            OldWindowProcedure = (WNDPROC)SetWindowLongPtrA(Window, GWLP_WNDPROC, (uint64_t)WndProc);
            ImGui::CreateContext();
            ImGuiIO& io = ImGui::GetIO();
            io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;     // Enable Keyboard Controls
            ImGui_ImplWin32_Init(Window);
            ImGui_ImplDX11_Init(GDevice, GDeviceContext);

            Initalized = true;
        }
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        // inital setup
        Functions::ReformatVector(Logs, 200);

        // main window section
        if (ImGui::Begin("GameSkeetaz", false))
        {
            if (ImGui::Button("About"))
            {
                ClientSection = false;
                CombatSection = false;
                ESPSection = false;
                AudioSection = false;
                DebugSection = false;
            } ImGui::SameLine();
            if (ImGui::Button("Client"))
            {
                ClientSection = true;
                CombatSection = false;
                ESPSection = false;
                AudioSection = false;
                DebugSection = false;
            } ImGui::SameLine();
            if (ImGui::Button("Combat"))
            {
                ClientSection = false;
                CombatSection = true;
                ESPSection = false;
                AudioSection = false;
                DebugSection = false;
            } ImGui::SameLine();
            if (ImGui::Button("ESP"))
            {
                ClientSection = false;
                CombatSection = false;
                ESPSection = true;
                AudioSection = false;
                DebugSection = false;
            } ImGui::SameLine();
            if (ImGui::Button("Audio"))
            {
                ClientSection = false;
                CombatSection = false;
                ESPSection = false;
                AudioSection = true;
                DebugSection = false;
            } ImGui::SameLine();
            if (ImGui::Button("Debug"))
            {
                ClientSection = false;
                CombatSection = false;
                ESPSection = false;
                AudioSection = false;
                DebugSection = true;
            }
            if (ClientSection) // client section
            {
                if (ImGui::Checkbox("Full Bright", &FullBright)) GameAssembly::SetFullBright(FullBright); // finished
                if (ImGui::Checkbox("Freecam", &FreeCam)) GameAssembly::SetFreeCamState(FreeCam);
                if (ImGui::Checkbox("Client Godmode", &ClientGodmode)) GameAssembly::SetClientGodmode(ClientGodmode); // finished
                if (ImGui::Checkbox("Noclip", &Noclip)) GameAssembly::SetNoclipState(Noclip);
                if (ImGui::Checkbox("Infinite Stamina", &InfiniteStamina)) GameAssembly::SetInfiniteStamina(InfiniteStamina); // finished
                if (ImGui::Checkbox("Movement Speed Enabled", &MovementSpeedHookEnabled)) GameAssembly::SetMovementSpeed(MovementSpeedHookEnabled, MovementSpeed); // finished
                if (ImGui::SliderFloat("Movement Speed", &MovementSpeed, 0, 20)) GameAssembly::SetMovementSpeed(MovementSpeedHookEnabled, MovementSpeed); // linked to above feature
            }
            else if (CombatSection) // combat section
            {
                if (ImGui::CollapsingHeader("Humans"))
                {
                    ImGui::Checkbox("Aimbot", &Aimbot);
                    ImGui::Checkbox("Team Kill", &TeamKill);
                    ImGui::Checkbox("Triggerbot", &Triggerbot);
                    ImGui::Checkbox("Silent Aim", &SilentAim);
                    if (ImGui::Checkbox("Recoil Reducer", &ReducedRecoil)) GameAssembly::ChangeRecoil(ReducedRecoil, RecoilAmount);
                    if (ImGui::SliderInt("Recoil Divisor", (int*)&RecoilAmount, 0, 10)) GameAssembly::ChangeRecoil(ReducedRecoil, RecoilAmount);
                    if (ImGui::Button("Head")) AimFor = AIMING_AT_HEAD; ImGui::SameLine();
                    if (ImGui::Button("Torso")) AimFor = AIMING_AT_TORSO; ImGui::SameLine();
                    if (ImGui::Button("Random")) AimFor = AIMING_AT_RANDOM;
                }

                if (ImGui::CollapsingHeader("SCP"))
                {
                    ImGui::Text("Bruh moment");
                    // nothing cause idk for scps
                }
            }
            else if (ESPSection) // goal right now is to get ESP working because thats the bare minimum for a cheat
            {
                ImGui::Checkbox("ESP Enabled", &ESPEnabled);
                ImGui::Checkbox("Team ESP", &EspSettings.TeamEsp);
                ImGui::Checkbox("Weapons ESP", &EspSettings.WeaponsEsp);
                ImGui::Checkbox("Ammo ESP", &EspSettings.AmmoEsp);
                ImGui::Checkbox("Medkits ESP", &EspSettings.MedkitEsp);
                ImGui::Checkbox("Tracers", &EspSettings.Tracers);
                ImGui::Checkbox("Skeletons", &EspSettings.Skeletons);
            }
            else if (AudioSection)
            {
                // will get added soon after all of the game mechanic shit is added
            }
            else if (DebugSection) // debug section
            {
                if (ImGui::SmallButton("Clear")) Logs.clear();
                ImGui::BeginChild("##log", ImVec2(0.0f, 0.0f), true, 0);
                {
                    for (uint64_t i = 0; i < Logs.size(); i++)
                    {
                        ImGui::TextUnformatted(Logs[i].c_str());
                    }
                    ImGui::EndChild();
                }
            }
            else // default
            {
                BuildInformation();
                if (ImGui::CollapsingHeader("Developers"))
                {
                    ImGui::Text("Cypher | AntiCheat & UI side | discord: wcypher");
                    ImGui::Text("GamingMonkey420 | SCP:SL & Features side | discord: fapboss (alt)");
                    if (ImGui::Button("Copy Discord Invite")) ImGui::SetClipboardText(DiscordInvite);
                }
                if (ImGui::Button("Test")) GameAssembly::TestFeature();
                ImGui::Checkbox("Explorer", &ExplorerEnabled);
                if (ExplorerEnabled)
                {
                    if (ImGui::Button("Add host tree")) CurrentHost = Explorer::CreateHostTreeNode("Host Tree", &TextLabels);
                    if (ImGui::Button("Add host tree 2")) CurrentHost = Explorer::CreateHostTreeNode("Host Tree 2", &TextLabels);
                    if (ImGui::Button("Add Tree")) SubTree = Explorer::CreateTreeNode(CurrentHost, "Sub-Tree", &TextLabels);
                    if (ImGui::Button("Add Label"))
                    {
                        Properties.push_back(Explorer::CreateTextLabel("Vector: X=2.128 Y=39.11 Z=88"));
                        TEXT_LABEL Label = Explorer::CreateTextLabel("Example Element", &Properties);
                        TextLabels.push_back(Label);
                    }
                }
            }
        }
        ImGui::End();

        // checkboxes
        if (Aimbot) GameAssembly::AimbotScan(AimFor, TeamKill);
        if (SilentAim) GameAssembly::SilentAimScan(AimFor, TeamKill);
        if (ESPEnabled) GameAssembly::RenderEsp(This, EspSettings);
        if (ExplorerEnabled) RenderTreeView();
        if (InfiniteStamina) GameAssembly::SetInfiniteStamina(true); // sets the stamina every frame

        ImGui::EndFrame();
        ImGui::Render();

        GDeviceContext->OMSetRenderTargets(1, &GMainRenderTargetView, NULL);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
	}
}