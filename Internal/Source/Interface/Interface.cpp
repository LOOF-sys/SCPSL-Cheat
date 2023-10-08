#include "imgui/imgui.h"
#include "imgui/imgui_internal.h"
#include "imgui/imgui_impl_dx11.h"
#include "imgui/imgui_impl_win32.h"
#include "..\Source.hpp"
#include "..\Functions\Functions.hpp"
#include "..\Offsets\Offsets.hpp"
#include "..\GameAssembly\GameAssembly.hpp"
#include "minhook/MinHook.h"

#if (DEBUG_MODE)
#define AlertDebugger(Text) Functions::ThrowDebugException(Text, 0);
#define AlertDebuggerInDepth(Text, ExtraInfo) Functions::ThrowDebugException(Text, ExtraInfo)
#define DisplayDebugInfo(Text) Functions::DebugInformation(Text);
#else
#define AlertDebugger(Text) 
#define AlertDebuggerInDepth(Text, ExtraInfo)
#endif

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
std::vector<std::string> Logs = {};
bool DebugConsoleOpened = false;
bool AutoSprint = false;

namespace Interface
{
    void Log(std::string Output)
    {
        return Logs.push_back(Output);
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

        // main window section
        ImGui::Begin("GameSkeetaz", false, ImGuiWindowFlags_MenuBar);
        {
            if (ImGui::BeginMenuBar())
            {
                if (ImGui::BeginMenu("Debug Console"))
                {
                    DebugConsoleOpened = true;
                }
                ImGui::EndMenuBar();
            }

            ImGui::Text("https://discord.gg/Mh4NaasVM3");
            if (ImGui::Button("Test")) GameAssembly::TestFeature();
            ImGui::Checkbox("Auto Sprint", &AutoSprint);
            // goal is to get ESP working which requires the entity lists
        }

        // checkboxes
        if (AutoSprint) GameAssembly::SetSprinting(true);

        // ingame console window
        if (DebugConsoleOpened)
        {
            ImGui::Begin("Debug Console", &DebugConsoleOpened);
            {
                if (ImGui::SmallButton("Clear")) Logs.clear();
                ImGui::BeginChild("##log", ImVec2(0.0f, 0.0f), true, 0);
                {
                    Functions::ReformatVector(Logs, 200);
                    for (uint64_t i = 0; i < Logs.size(); i++)
                    {
                        ImGui::TextUnformatted(Logs[i].c_str());
                    }
                    ImGui::EndChild();
                }
            }
        }

        ImGui::EndFrame();
        ImGui::Render();

        GDeviceContext->OMSetRenderTargets(1, &GMainRenderTargetView, NULL);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
	}
}