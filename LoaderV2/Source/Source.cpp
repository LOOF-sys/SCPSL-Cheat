#include "Source.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

FileBundler* bundler = nullptr;

#pragma region Types & Denitions

struct StateData {
	imanim::AbstractAnimation* anim;
	bool selected;
};

#define WND_SIZE_X 750 // 600
#define WND_SIZE_Y 650 // 535
#define RGBToNormal(r, g, b) r / 255.f, g / 255.f, b / 255.f
#define WINDOW_FLAGS ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove

#define USERNAME_SIZE 32
#define TOKEN_SIZE 64

#pragma endregion
#pragma region Variables

static wchar_t* className = nullptr;
static wchar_t* windowName = nullptr;

static HWND window = 0;
static ID3D11Device* d3d_device = nullptr;
static ID3D11DeviceContext* d3d_context = nullptr;
static IDXGISwapChain* swap_chain = nullptr;
static ID3D11RenderTargetView* d3d_rendertarget = nullptr;

static int imgWidth = 0;
static int imgHeight = 0;
static ID3D11ShaderResourceView* d3d_textImage = nullptr;

static char usernameBuffer[USERNAME_SIZE + 1];
static char tokenBuffer[TOKEN_SIZE + 1];

static ImFont* bottomButtonsFont = nullptr;
static ImFont* boldHeaderFont = nullptr;

static std::map<const ImGuiID, imanim::AbstractAnimation*> id2anim;

#pragma endregion
#pragma region Functions

int GetRandomNumber(int lb, int ub) {
	return (rand() % (ub - lb + 1)) + lb;
}
void GenerateRandomChars(wchar_t* buff, size_t len) {
	for (size_t i = 0; i < len; i++)
		buff[i] = (wchar_t)ValidChars[GetRandomNumber(0, VALID_CHARS_LEN - 1)];
}
float Clamp(float val, float min, float max) {
	if (val > max)
		return max;
	if (val < min)
		return min;

	return val;
}

static void ResizeWindow(UINT w, UINT h) {
	if (!swap_chain)
		return;

	if (d3d_rendertarget) {
		d3d_context->OMSetRenderTargets(0, 0, 0);
		d3d_rendertarget->Release();
		d3d_rendertarget = nullptr;
	}

	swap_chain->ResizeBuffers(0, w, h, DXGI_FORMAT_UNKNOWN, 0);

	ID3D11Texture2D* buff;
	swap_chain->GetBuffer(0, IID_PPV_ARGS(&buff));
	d3d_device->CreateRenderTargetView(buff, 0, &d3d_rendertarget);
	buff->Release();

	if (!d3d_rendertarget) {
		DestroyWindow(window);
		UnregisterClass(className, 0);

		if (swap_chain)
			swap_chain->Release();
		if (d3d_context)
			d3d_context->Release();
		if (d3d_device)
			d3d_device->Release();

		MessageBoxA(0, "Failed to create render target.", "Loader", MB_ICONERROR | MB_OK);
		PostQuitMessage(0);
	}
}

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);
static LRESULT WINAPI LoaderWndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
	ImGui_ImplWin32_WndProcHandler(hwnd, msg, wp, lp);

	switch (msg)
	{
		case WM_DESTROY:
			PostQuitMessage(0);
			break;

		case WM_SIZE:
			ResizeWindow(LOWORD(lp), HIWORD(lp));
			break;

		case WM_SYSCOMMAND:
			if ((wp & 0xfff0) == SC_KEYMENU)
				return FALSE;

			break;
	}

	return DefWindowProc(hwnd, msg, wp, lp);
}

static bool GameButton(const char* label, void* image, const ImVec2& size_arg, bool selected) {
	ImGuiWindow* wnd = ImGui::GetCurrentWindow();
	if (wnd->SkipItems)
		return false;

	ImGuiContext* ctx = ImGui::GetCurrentContext();
	const ImGuiStyle& style = ctx->Style;
	const ImGuiID id = wnd->GetID(label);
	const ImVec2 label_size = ImGui::CalcTextSize(label, NULL, true);

	ImVec2 pos = wnd->DC.CursorPos;
	ImVec2 size = ImGui::CalcItemSize(size_arg, label_size.x + style.FramePadding.x * 2.0f, label_size.y + style.FramePadding.y * 2.0f);

	const ImRect bb(pos, pos + size);
	ImGui::ItemSize(size, style.FramePadding.y);
	if (!ImGui::ItemAdd(bb, id))
		return false;

	bool hovered, held;
	bool pressed = ImGui::ButtonBehavior(bb, id, &hovered, &held, 0);

	// Render
	const ImU32 col = ImGui::GetColorU32((held && hovered) ? ImGuiCol_ButtonActive : hovered ? ImGuiCol_ButtonHovered : ImGuiCol_Button);
	ImGui::RenderNavHighlight(bb, id);
	ImGui::RenderFrame(bb.Min, bb.Max, col, true, style.FrameRounding);
	//ImGui::RenderFrame(bb.Min + ImVec2(style.FrameBorderSize, style.FrameBorderSize), ImVec2(bb.Min.x + 20, bb.Max.y - style.FrameBorderSize), IM_COL32(255, 0, 150, 255));

	ImVec2 offset = ImVec2(style.FrameBorderSize, style.FrameBorderSize);
	
	float middle = imgWidth / 2;
	float half = size.x;
	ImVec2 uv0 = ImVec2((middle - half) / imgWidth, 0);
	ImVec2 uv1 = ImVec2((middle + half) / imgWidth, 1);
	wnd->DrawList->AddImage(image, bb.Min + offset, ImVec2(bb.Min.x + size.y, bb.Max.y - offset.y));

	/*float middle = imgHeight / 2;
	float half = size.y;
	ImVec2 uv0 = ImVec2(0, (middle - half) / imgHeight);
	ImVec2 uv1 = ImVec2(1, (middle + half) / imgHeight);
	wnd->DrawList->AddImage(image, bb.Min + ImVec2(style.FrameBorderSize, style.FrameBorderSize), bb.Max - ImVec2(style.FrameBorderSize, style.FrameBorderSize), uv0, uv1);*/

	if (ctx->LogEnabled)
		ImGui::LogSetNextTextDecoration("[", "]");
	ImGui::RenderTextClipped(bb.Min + style.FramePadding + ImVec2(size.y, 0), bb.Max - style.FramePadding, label, NULL, &label_size, style.ButtonTextAlign, &bb);

	// Automatically close popups
	//if (pressed && !(flags & ImGuiButtonFlags_DontClosePopups) && (window->Flags & ImGuiWindowFlags_Popup))
	//    CloseCurrentPopup();

	return pressed;
}
static void DrawUI() {
#define FADE_OUT_TIME 0.5f
#define FADE_OUT_TYPE imanim::EasingCurve::Type::InOutCubic

	static ImVec4 backgroundDimColor(0.5f, 0.5f, 0.5f, 0.5f);
	static ImVec4 verifyLoginColor(1, 1, 1, 1);

	static imanim::ImVec4Anim* bgDimAnim = nullptr;
	if (!bgDimAnim) {
		bgDimAnim = new imanim::ImVec4Anim(&backgroundDimColor);
		bgDimAnim->setDuration(FADE_OUT_TIME);
		bgDimAnim->setStartValue(backgroundDimColor);
		//bgDimAnim->setEndValue(ImVec4(0.5f, 0.5f, 0.5f, 0));
		bgDimAnim->setEasingCurve(imanim::EasingCurve::Type::InOutCubic);
	}
	static imanim::ImVec4Anim* verifyTextAnim = nullptr;
	if (!verifyTextAnim) {
		verifyTextAnim = new imanim::ImVec4Anim(&verifyLoginColor);
		verifyTextAnim->setDuration(0.3f);
		verifyTextAnim->setStartValue(verifyLoginColor);
		verifyTextAnim->setEndValue(ImVec4(0.7f, 0.7f, 0.7f, 1));
		verifyTextAnim->setEasingCurve(imanim::EasingCurve::Type::InOutSine);
		verifyTextAnim->setLoopCount(-1);
		verifyTextAnim->start();
	}

	static bool didFadeout = false;
	if (!didFadeout && !LoginManager::VerifingLogin) {
		verifyTextAnim->stop();
		verifyTextAnim->setDuration(FADE_OUT_TIME);
		verifyTextAnim->setEndValue(ImVec4(verifyLoginColor.x, verifyLoginColor.y, verifyLoginColor.z, 0));
		verifyTextAnim->setEasingCurve(FADE_OUT_TYPE);
		verifyTextAnim->setLoopCount(1);

		bgDimAnim->setEndValue(LoginManager::IsLoggedIn ? ImVec4(0, 1, 0, 0) : ImVec4(1, 0, 0, 0));

		verifyTextAnim->start();
		bgDimAnim->start();

		didFadeout = true;
	}

	RECT crect;
	GetClientRect(window, &crect);

	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
	ImGui::Begin("##loader", 0, WINDOW_FLAGS);
	ImVec2 wsize = ImVec2(crect.right, crect.bottom);
	ImGui::SetWindowSize(wsize);
	ImGui::SetWindowPos(ImVec2(0, 0));

	ImGuiIO& io = ImGui::GetIO();
	ImGuiStyle& style = ImGui::GetStyle();
	ImGuiContext* ctx = ImGui::GetCurrentContext();
	ImDrawList* draw = ImGui::GetWindowDrawList();

	if (!LoginManager::IsLoggedIn || LoginManager::VerifingLogin) {
		// Show this when the user is not logged in

		float checkboxH = ctx->FontSize + style.FramePadding.y * 2.f;

		ImVec2 textboxSize = ImGui::CalcItemSize(ImVec2(0, 0), ImGui::CalcItemWidth(), ctx->FontSize + style.FramePadding.y * 2.f);
		ImVec2 xpadding = ImVec2((wsize.x - textboxSize.x) / 2, 0);
		ImVec2 ypadding = ImVec2(0, (wsize.y - textboxSize.y * 2 - 10 - checkboxH) / 2);

		bool isDisabled = false;
		if (LoginManager::LoggingIn || LoginManager::VerifingLogin) {
			ImGui::BeginDisabled();
			isDisabled = true;
		}

		ImGui::Dummy(ypadding);
		ImGui::Dummy(xpadding);
		ImGui::SameLine();
		ImGui::InputTextWithHint("##username", "Username", usernameBuffer, USERNAME_SIZE);

		ImGui::Dummy(ImVec2(0, 10));

		ImGui::Dummy(xpadding);
		ImGui::SameLine();
		ImGui::InputTextWithHint("##usertoken", "Login Token", tokenBuffer, TOKEN_SIZE, ImGuiInputTextFlags_Password);

		ImGui::Dummy(ImVec2(0, 10));

		ImGui::Dummy(xpadding);
		ImGui::SameLine();
		ImGui::Checkbox("Remember me", &LoginManager::RememberMe);
		ImVec2 itemSize = ImGui::GetItemRectSize();
		ImVec2 btnSize = ImGui::CalcButtonSize("Login");

		ImGui::SameLine();
		ImGui::Dummy(ImVec2(textboxSize.x - (itemSize.x + btnSize.x), 0));
		ImGui::SameLine();
		if (ImGui::Button("Login"))
			LoginManager::Login(usernameBuffer, tokenBuffer);

		if (isDisabled)
			ImGui::EndDisabled();
	}
	else {
		// Show this when the user is logged in
		
		ImGuiWindow* wnd = ImGui::GetCurrentWindow();
		float maxHeight = wsize.y - 50 - 5;

		ImGui::Dummy(ImVec2(0, 5));
		ImGui::Dummy(ImVec2(5, 0));
		ImGui::SameLine();
		ImGui::BeginGroup();

		ImVec2 start = ImGui::GetCursorPos();

		// The games that are supported
		ImVec2 gameChildSize = ImVec2(250, maxHeight);
		{
			ImGui::BeginChild("##games", gameChildSize, true);

			{
				ImGui::Dummy(ImVec2(0, 5));
				ImGui::Dummy(ImVec2(5, 0));
				ImGui::SameLine();
				ImGui::BeginGroup();

				ImGui::PushFont(bottomButtonsFont);
				ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetColorU32(ImGuiCol_Border));

				ImVec2 btnSize = ImVec2(gameChildSize.x - (5 * 2) - style.ScrollbarSize, 36);

				GameButton("SCP:SL", d3d_textImage, btnSize, true);

				ImGui::Dummy(ImVec2(0, 5));

				GameButton("SCP:SL MP2", d3d_textImage, btnSize, false);

				ImGui::PopStyleColor();
				ImGui::PopFont();
				ImGui::EndGroup();
			}

			ImGui::EndChild();
		}

		ImGui::SameLine();
		ImGui::Dummy(ImVec2(10, 0));
		ImGui::SameLine();

		// Info about that version
		ImVec2 infoChildSize = ImVec2(wsize.x - gameChildSize.x - (10 + 10), maxHeight);
		{
			ImGui::BeginChild("##info", infoChildSize, true);

			ImGui::Text("Some info here");

			ImGui::EndChild();
		}

		ImGui::Dummy(ImVec2(0, 4));

		// Buttons
		{
			ImGui::PushFont(bottomButtonsFont);

			float btnHeight = wsize.y - 5 - maxHeight - (4 * 2);

			ImGui::Button("Refresh", ImVec2(gameChildSize.x, btnHeight - 1));
			float spaceLeft = wsize.x - gameChildSize.x - 20;

			ImGui::SameLine();
			ImGui::Dummy(ImVec2(10, 0));
			ImGui::SameLine();

			// Right buttons
			{
				float btnSizes = (spaceLeft - 5) / 2;

				ImGui::Button("Account", ImVec2(btnSizes, btnHeight - 1));

				ImGui::SameLine();
				ImGui::Dummy(ImVec2(5, 0));
				ImGui::SameLine();

				ImGui::Button("Load", ImVec2(btnSizes, btnHeight - 1));
			}

			ImGui::PopFont();
		}

		ImGui::EndGroup();
	}

	bgDimAnim->update();
	verifyTextAnim->update();

	draw->AddRectFilled(ImVec2(0, 0), wsize, ImGui::ColorConvertFloat4ToU32(backgroundDimColor));
	{
		ImGui::PushFont(boldHeaderFont);
		ImVec2 verifyTextSize = ImGui::CalcTextSize("Verifying Login");

		ImVec2 center = ImVec2(wsize.x / 2, wsize.y / 2);
		center.x -= verifyTextSize.x / 2;
		center.y -= verifyTextSize.y / 2;

		draw->AddText(center, ImGui::ColorConvertFloat4ToU32(verifyLoginColor), "Verifying Login");
		ImGui::PopFont();
	}

	ImGui::End();
	ImGui::PopStyleVar();
}

#pragma endregion


int main() {
	srand(time(0));

	// Get the lengths of our random strings
	int classNameLen = GetRandomNumber(5, 32);
	int windowNameLen = GetRandomNumber(5, 32);

	// Allocated memory for the random string
	className = new wchar_t[classNameLen + 1];
	windowName = new wchar_t[windowNameLen + 1];
	memset(className, 0, (classNameLen + 1) * sizeof(wchar_t));
	memset(windowName, 0, (windowNameLen + 1) * sizeof(wchar_t));

	// Set the allocated space to our random string
	GenerateRandomChars(className, classNameLen);
	GenerateRandomChars(windowName, windowNameLen);

#if _DEBUG
	HWND consoleWnd = GetConsoleWindow();

	// Set the console window's title to our random string
	// Only do this in Debug cause Release does not have a console
	SetWindowText(consoleWnd, windowName);
#endif

	bundler = new FileBundler(FileBundlerData::BundledFile);

	// Get the current login data that the user can have on the pc
	// Login data meant as the login data for the loader
	LoginManager::Init();

	// Register the window class
	WNDCLASSEX wc;
	wc.cbSize = sizeof(WNDCLASSEXA);
	wc.style = CS_OWNDC;
	wc.lpfnWndProc = LoaderWndProc;
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hInstance = 0;
	wc.hIcon = 0;
	wc.hCursor = LoadCursor(0, IDC_ARROW);
	wc.hbrBackground = 0;
	wc.lpszMenuName = 0;
	wc.lpszClassName = className;
	wc.hIconSm = 0;
	if (!RegisterClassEx(&wc)) {
		MessageBoxA(0, "Failed to register wnd class.", "Loader", MB_ICONERROR | MB_OK);
		return 1;
	}

	// Window creation
	{
		// Get screen resolution
		int width = GetSystemMetrics(SM_CXSCREEN);
		int height = GetSystemMetrics(SM_CYSCREEN);

		// Create the window
		window = CreateWindowEx(
			0,
			className,
			windowName,
			WS_CAPTION | WS_MINIMIZEBOX | WS_SYSMENU,
			(width / 2) - (WND_SIZE_X / 2),
			(height / 2) - (WND_SIZE_Y / 2),
			WND_SIZE_X,
			WND_SIZE_Y,
			0, 0, 0, 0
		);
		if (!window) {
			UnregisterClass(wc.lpszClassName, 0);

			MessageBoxA(0, "Failed to create window.", "Loader", MB_ICONERROR | MB_OK);
			return 1;
		}
	}

	// D3D creation
	{
		DXGI_SWAP_CHAIN_DESC scd{ 0 };
		scd.BufferCount = 2;
		scd.BufferDesc.Width = 0;
		scd.BufferDesc.Height = 0;
		scd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
		scd.BufferDesc.RefreshRate.Numerator = 60;
		scd.BufferDesc.RefreshRate.Denominator = 1;
		scd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
		scd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
		scd.OutputWindow = window;
		scd.SampleDesc.Count = 1;
		scd.SampleDesc.Quality = 0;
		scd.Windowed = TRUE;
		scd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

		UINT flags = 0;
		flags |= D3D11_CREATE_DEVICE_BGRA_SUPPORT;

		const D3D_FEATURE_LEVEL levels[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0 };
		HRESULT res = D3D11CreateDeviceAndSwapChain(
			0,
			D3D_DRIVER_TYPE_HARDWARE,
			0,
			flags,
			levels,
			2,
			D3D11_SDK_VERSION,
			&scd,
			&swap_chain,
			&d3d_device,
			nullptr,
			&d3d_context
		);
		if (res == DXGI_ERROR_UNSUPPORTED)
			res = D3D11CreateDeviceAndSwapChain(
				0,
				D3D_DRIVER_TYPE_WARP,
				0,
				flags,
				levels,
				2,
				D3D11_SDK_VERSION,
				&scd,
				&swap_chain,
				&d3d_device,
				nullptr,
				&d3d_context
			);

		if (res != S_OK) {
			DestroyWindow(window);
			UnregisterClass(wc.lpszClassName, 0);

			MessageBoxA(0, "Failed to create d3d", "Loader", MB_ICONERROR | MB_OK);
			return 1;
		}
	}

	// Show our window
	ShowWindow(window, SW_SHOWDEFAULT);
	UpdateWindow(window);

	// Create our d3d render target
	{
		ID3D11Texture2D* buff;
		swap_chain->GetBuffer(0, IID_PPV_ARGS(&buff));
		d3d_device->CreateRenderTargetView(buff, 0, &d3d_rendertarget);
		buff->Release();

		if (!d3d_rendertarget) {
			DestroyWindow(window);
			UnregisterClass(wc.lpszClassName, 0);

			if (swap_chain)
				swap_chain->Release();
			if (d3d_context)
				d3d_context->Release();
			if (d3d_device)
				d3d_device->Release();

			MessageBoxA(0, "Failed to create render target.", "Loader", MB_ICONERROR | MB_OK);
			return 1;
		}
	}

	ImGuiContext* ictx = ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	ImGuiStyle& style = ImGui::GetStyle();
	bool done = false;

	// Create pixel shaders
	{
		
	}

	// Create static images
	{
		ResourceFolder* images = bundler->GetFolder("Images");
		if (images) {
			ResourceFile* testimg = images->GetFile("test.png");

			int iw, ih;
			byte* idata = stbi_load_from_memory(
				testimg->Data,
				testimg->Size,
				&iw,
				&ih,
				nullptr,
				4
			);
			imgWidth = iw;
			imgHeight = ih;

			D3D11_TEXTURE2D_DESC desc{ 0 };
			desc.Width = iw;
			desc.Height = ih;
			desc.MipLevels = 1;
			desc.ArraySize = 1;
			desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
			desc.SampleDesc.Count = 1;
			desc.Usage = D3D11_USAGE_DEFAULT;
			desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
			desc.CPUAccessFlags = 0;

			D3D11_SUBRESOURCE_DATA sub;
			sub.pSysMem = idata;
			sub.SysMemPitch = desc.Width * 4;
			sub.SysMemSlicePitch = 0;

			ID3D11Texture2D* tex = nullptr;
			HRESULT hr = d3d_device->CreateTexture2D(&desc, &sub, &tex);
			
			D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
			ZeroMemory(&srvDesc, sizeof(srvDesc));
			srvDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
			srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
			srvDesc.Texture2D.MipLevels = desc.MipLevels;
			srvDesc.Texture2D.MostDetailedMip = 0;

			d3d_device->CreateShaderResourceView(tex, &srvDesc, &d3d_textImage);
			tex->Release();

			stbi_image_free(idata);
		}
	}

	// ImGui IO
	{
		ResourceFolder* fonts = bundler->GetFolder("Fonts");
		ResourceFile* normal = fonts->GetFile("segoeui.ttf");
		ResourceFile* normalBold = fonts->GetFile("segoeuib.ttf");

		io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;
		io.Fonts->AddFontFromMemoryTTF(normal->Data, normal->Size, 18);
		bottomButtonsFont = io.Fonts->AddFontFromMemoryTTF(normalBold->Data, normalBold->Size, 22);
		boldHeaderFont = io.Fonts->AddFontFromMemoryTTF(normalBold->Data, normalBold->Size, 36);
	} 
	// ImGui Style
	{
		//style.FrameRounding = 3.f;
		//style.PopupRounding = 2.f;

		style.ChildBorderSize = 1;
		style.FrameBorderSize = 1;
		style.ScrollbarSize = 5.f;

		style.ItemSpacing = ImVec2(0, 0);
		style.FramePadding = ImVec2(2, 2);

		//3, 7, 252
		style.Colors[ImGuiCol_Border] = ImVec4(RGBToNormal(91, 24, 184), 1);
		style.Colors[ImGuiCol_TitleBg] = ImVec4(RGBToNormal(125, 37, 247), 1);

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

	ImGui_ImplWin32_Init(window);
	ImGui_ImplDX11_Init(d3d_device, d3d_context);

	static const float clear[4] = { 0, 0, 0, 0 };
	while (!done) {
		MSG msg{ 0 };
		while (PeekMessage(&msg, NULL, 0U, 0U, PM_REMOVE))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
			if (msg.message == WM_QUIT)
				done = true;
		}
		if (done)
			break;

		if (!d3d_rendertarget)
			continue;

		d3d_context->OMSetRenderTargets(1, &d3d_rendertarget, 0);
		d3d_context->ClearRenderTargetView(d3d_rendertarget, clear);

		ImGui_ImplDX11_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();

		DrawUI();

		ImGui::Render();
		ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

		// Leave this on VSync enables, otherwise your CPU usage will go up by alot
		swap_chain->Present(1, 0);
	}

	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();

EXIT_LOADER:
	ImGui::DestroyContext();

	DestroyWindow(window);
	UnregisterClass(wc.lpszClassName, 0);

	if (d3d_rendertarget)
		d3d_rendertarget->Release();
	if (swap_chain)
		swap_chain->Release();
	if (d3d_context)
		d3d_context->Release();
	if (d3d_device)
		d3d_device->Release();

	return 0;
}
#if !_DEBUG
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR lpCmdLine, int nCmdShow) {
	main();
}
#endif