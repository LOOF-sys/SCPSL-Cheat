#include "imgui/imgui.h"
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
bool MainWindowOpened = false;
bool AutoSprint = false;
float SelectedWalkSpeed = 1;

namespace Interface
{
    // function called inside the hook for IDXGISwapChain::Present
	void RenderInterface(IDXGISwapChain* This)
	{
        if (!Initalized)
        {
            if (!SUCCEEDED(This->GetDevice(__uuidof(ID3D11Device), (void**)&GDevice)))
            {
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

        ImGui::Begin("GameSkeetaz", &MainWindowOpened); // main menu section
        {
            ImGui::Text("Test");
            if (ImGui::SliderFloat("WalkSpeed", &SelectedWalkSpeed, 0, 100))
            {
                GameAssembly::SetWalkSpeed(SelectedWalkSpeed);
            }
            ImGui::Checkbox("Auto Sprint", &AutoSprint);
        }
        if (AutoSprint) GameAssembly::SetSprinting(true);
        ImGui::EndFrame();
        ImGui::Render();

        GDeviceContext->OMSetRenderTargets(1, &GMainRenderTargetView, NULL);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
	}
}