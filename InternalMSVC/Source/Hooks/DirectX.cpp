#include "../Source.hpp"

#define RGBToNormal(r, g, b) r / 255.f, g / 255.f, b / 255.f

__forceinline void InitImGui() {
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	ImGuiStyle& style = ImGui::GetStyle();

	io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;

	// Style
	{
		style.WindowRounding = 5.f;
		style.FrameRounding = 3.f;
		style.PopupRounding = 2.f;

		style.ChildBorderSize = 0;
		style.FrameBorderSize = 1;
		style.WindowBorderSize = 2;
		style.ScrollbarSize = 5.f;

		style.ItemSpacing = ImVec2(0, 0);

		//3, 7, 252
		style.Colors[ImGuiCol_Border] = ImVec4(RGBToNormal(91, 24, 184), 1);

		// Slider
		style.Colors[ImGuiCol_SliderGrab] = ImVec4(RGBToNormal(120, 120, 120), 1);
		style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(RGBToNormal(200, 200, 200), 1);

		// Button
		style.Colors[ImGuiCol_Button] = ImVec4(0, 0, 0, 0);
		style.Colors[ImGuiCol_ButtonActive] = ImVec4(RGBToNormal(125, 37, 247), 1);
		style.Colors[ImGuiCol_ButtonHovered] = ImVec4(RGBToNormal(141, 66, 245), 1);

		// Listbox
		style.Colors[ImGuiCol_Header] = ImVec4(RGBToNormal(70, 70, 70), 1);
		style.Colors[ImGuiCol_HeaderActive] = ImVec4(RGBToNormal(125, 37, 247), 1);
		style.Colors[ImGuiCol_HeaderHovered] = ImVec4(RGBToNormal(141, 66, 245), 1);

		// Elements
		style.Colors[ImGuiCol_FrameBg] = ImVec4(RGBToNormal(30, 30, 30), 1);
		style.Colors[ImGuiCol_FrameBgActive] = ImVec4(RGBToNormal(125, 37, 247), 1);
		style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(RGBToNormal(141, 66, 245), 1);

		style.Colors[ImGuiCol_CheckMark] = ImVec4(RGBToNormal(200, 200, 200), 1);
	}

	ImGui_ImplWin32_Init(_g->window);
	ImGui_ImplDX11_Init(_g->device, _g->context);
}

Keybind* Hooks::panic = nullptr;
fPresent Hooks::oPresent = nullptr;
fResizeBuffers Hooks::oResizeBuffers = nullptr;
fWNDPROC Hooks::oWNDPROC = nullptr;

bool skippedFirst = false;
bool init = false;
bool imguiInit = false;
HRESULT WINAPI Hooks::hkPresent(IDXGISwapChain* swap, UINT sync, UINT flags) {
	if (!skippedFirst) {
		skippedFirst = true;
		return oPresent(swap, sync, flags);
	}

	if (!init) {
		if (SUCCEEDED(swap->GetDevice(__uuidof(ID3D11Device), (void**)&_g->device))) {

			// Sets the global swapChain
			_g->swapChain = swap;

			// Gets the Device Context
			_g->device->GetImmediateContext(&_g->context);

			// Set the global window
			DXGI_SWAP_CHAIN_DESC sd;
			swap->GetDesc(&sd);
			_g->window = sd.OutputWindow;

			// Create render target
			ID3D11Texture2D* backBuffer;
			swap->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&backBuffer);
			_g->device->CreateRenderTargetView(backBuffer, 0, &_g->renderTarget);
			backBuffer->Release();

			// Hook wnd proc
			oWNDPROC = (WNDPROC)SetWindowLongPtr(_g->window, GWLP_WNDPROC, (LONG_PTR)hkWndProc);

			MenuUI::D3DInit(_g->device, swap); // Images/Textures should be created here

			init = true;
		}
		else return oPresent(swap, sync, flags);
	}

	// If enabled all rendering will be skipped
	if (!panic)
		panic = Keybind::CreateKeybind("Panic", Keybind::Keys::O, Keybind::KS_Toggle);
	if (panic->IsKeybindActive())
		return oPresent(swap, sync, flags);

	_g->context->OMSetRenderTargets(1, &_g->renderTarget, 0);

	D2DUtils::Present(swap, sync, flags);

	if (!imguiInit) {
		InitImGui();
		imguiInit = true;
	}

	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();

	MenuUI::Render();
	ExplorerUI::Render();

	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

	return oPresent(swap, sync, flags);
}
HRESULT WINAPI Hooks::hkResizeBuffers(IDXGISwapChain* swap, UINT cnt, UINT w, UINT h, DXGI_FORMAT fmt, UINT flags) {
	if (!init)
		return oResizeBuffers(swap, cnt, w, h, fmt, flags);

	if (_g->renderTarget) {
		_g->context->OMSetRenderTargets(0, 0, 0);
		ULONG refs = _g->renderTarget->Release();
	}

	D2DUtils::InvalidateSurface();

	HRESULT hr = oResizeBuffers(swap, cnt, w, h, fmt, flags);

	ID3D11Texture2D* buff;
	swap->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&buff);
	_g->device->CreateRenderTargetView(buff, 0, &_g->renderTarget);
	buff->Release();

	D3D11_VIEWPORT vp;
	vp.Width = w;
	vp.Height = h;
	vp.MinDepth = 0;
	vp.MaxDepth = 1;
	vp.TopLeftX = 0;
	vp.TopLeftY = 0;

	_g->context->RSSetViewports(1, &vp);

	return hr;
	//return oResizeBuffers(swap, cnt, w, h, fmt, flags);
}

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);
LRESULT WINAPI Hooks::hkWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
	if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
		return TRUE;

	if (D2DUtils::WndProc(hWnd, msg, wParam, lParam))
		return TRUE;

	Keybind::onWndProc(hWnd, msg, wParam, lParam);

	return CallWindowProc(oWNDPROC, hWnd, msg, wParam, lParam);
}

void Hooks::HookDX() {
	if (D3DUtils::Init() != D3DUtils::Success) {
#if !PRODUCTION
		logger->Error("Failed to init D3D");
#else
		logger->Error("[0x3]: 0x1");
#endif // !PRODUCTION

		RtlExitUserProcess(0); // Nothing we can do about this
		return;
	}

	if (D3DUtils::Bind(8, hkPresent, (void**)&oPresent) != D3DUtils::Success) {
#if !PRODUCTION
		logger->Error("Failed to hook present");
#else
		logger->Error("[0x3]: 0x2");
#endif // !PRODUCTION

		RtlExitUserProcess(0);
		return;
	}

	if (D3DUtils::Bind(13, hkResizeBuffers, (void**)&oResizeBuffers) != D3DUtils::Success) {
#if !PRODUCTION
		logger->Error("Failed to hook resize");
#else
		logger->Error("[0x3]: 0x3");
#endif // !PRODUCTION

		RtlExitUserProcess(0); // We might not need to exit because of resize
		// but we do it anyway
		return;
	}
}