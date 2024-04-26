#include "../Source.hpp"

#pragma region Variables

static ID2D1Factory* m_d2dFactory = nullptr;
static IDWriteFactory* m_d2dWriteFactory = nullptr;

static IDXGISurface* m_d2dSurface = nullptr;
static ID2D1RenderTarget* m_d2dRenderTarget = nullptr;

static std::map<uint64_t, std::map<UINT, IDWriteTextFormat**>> cached_formats;

high_resolution_clock::time_point D2DRenderer::lastTime{};
float D2DRenderer::deltaTime = 0;

#pragma endregion
#pragma region Functions

static bool CreateRenderTarget() {
	if (!m_d2dSurface) {
		//std::cout << "Can't create rt due to no surface" << std::endl;
		return false;
	}

	if (m_d2dRenderTarget)
		return true;

	float dpi = GetDpiForWindow(_g->GetWindow());
	D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
		D2D1_RENDER_TARGET_TYPE_DEFAULT,
		D2D1::PixelFormat(DXGI_FORMAT_UNKNOWN, D2D1_ALPHA_MODE_PREMULTIPLIED),
		dpi,
		dpi
	);

	HRESULT hr = m_d2dFactory->CreateDxgiSurfaceRenderTarget(
		m_d2dSurface,
		&props,
		(ID2D1RenderTarget**)&m_d2dRenderTarget
	);

	return SUCCEEDED(hr) && m_d2dRenderTarget;
}
static __forceinline CustomRenderTarget* GetCustom() {
	return (CustomRenderTarget*)m_d2dRenderTarget;
}

#pragma endregion


bool D2DRenderer::InitD2D() {
	HRESULT hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, &m_d2dFactory);
	if (FAILED(hr) || !m_d2dFactory) {
#if !PRODUCTION
		logger->Error("Failed tor create d2d factory");
#else
		logger->Error("[0x3_1]: 0x1");
#endif
		return false;
	}

	hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(m_d2dWriteFactory), reinterpret_cast<IUnknown**>(&m_d2dWriteFactory));
	if (FAILED(hr) || !m_d2dWriteFactory) {
#if !PRODUCTION
		logger->Error("Failed to create write factory");
#else
		logger->Error("[0x3_1]: 0x2");
#endif 
		return false;
	}

	if (!FeatureManager::InvokeD2DInit())
		return false;
	if (!FeatureView::FVInit())
		return false;

	return true;
}
void D2DRenderer::DestroyD2D() {
	FeatureView::FVDestroy();
	FeatureManager::InvokeD2DDestroy();

	ClearFormatCache();

	if (m_d2dWriteFactory) {
		m_d2dWriteFactory->Release();
		m_d2dWriteFactory = nullptr;
	}

	if (m_d2dFactory) {
		m_d2dFactory->Release();
		m_d2dFactory = nullptr;
	}
}

void D2DRenderer::CreateSwapResources(IDXGISwapChain* swap, ID3D11RenderTargetView* rt, UINT w, UINT h) {
	if (!m_d2dFactory)
		return;
	
	if (!m_d2dSurface) {
		HRESULT hr = swap->GetBuffer(0, IID_PPV_ARGS(&m_d2dSurface));
		if (FAILED(hr) || !m_d2dSurface) {
#if !PRODUCTION
			logger->Error("Failed to get surface");
#else
			logger->Error("[0x3_4] 0x1");
#endif
			return;
		}
	}

	if (!CreateRenderTarget()) {
#if !PRODUCTION
		logger->Error("Failed to create rendertarget");
#else
		logger->Error("[0x3_2]: 0x2");
#endif 
		return;
	}

	auto crt = GetCustom();
	FeatureManager::InvokeRTInit(crt);
	FeatureView::InitResources(crt);
}

bool D2DRenderer::Present(IDXGISwapChain* swap, UINT sync, UINT flags) {
	if (!m_d2dRenderTarget)
		if (!CreateRenderTarget() || !m_d2dRenderTarget) // The second !m_d2dRenderTarget is here just to remove the warning
			return false;

	// delta time calculation
	high_resolution_clock::time_point curr = high_resolution_clock::now();
	auto millis = std::chrono::duration_cast<std::chrono::milliseconds>(curr - lastTime);

	deltaTime = max(abs(millis.count()) / 1000.f, 0);
	lastTime = curr;

	D2D1_SIZE_F size = m_d2dRenderTarget->GetSize();

	m_d2dRenderTarget->BeginDraw();
	m_d2dRenderTarget->SetTransform(D2D1::Matrix3x2F::Identity());

	UINT W = static_cast<UINT>(size.width);
	UINT H = static_cast<UINT>(size.height);

	auto crt = GetCustom();
	FeatureView::Render(crt, W, H);

	// Render features here
	PlayerESP::Render(crt, W, H);
	PlayerList::Render(crt, W, H);
	Aimbot::Render(crt, W, H);
	ShowLarryExits::Render(crt, W, H);
	CrosshairManager::Render(crt, W, H);

	if (m_d2dRenderTarget->EndDraw() == D2DERR_RECREATE_TARGET) {
		m_d2dRenderTarget->Release();
		m_d2dRenderTarget = nullptr;
	}

	return false;
}

void D2DRenderer::DestroySwapResources() {
	FeatureView::DestroyResources();
	FeatureManager::InvokeRTDestroy();

	if (m_d2dRenderTarget) {
		m_d2dRenderTarget->Release();
		m_d2dRenderTarget = nullptr;
	}

	if (m_d2dSurface) {
		m_d2dSurface->Release();
		m_d2dSurface = nullptr;
	}
}

ID2D1Factory* D2DRenderer::GetD2DFactory() {
	return m_d2dFactory;
}
IDWriteFactory* D2DRenderer::GetWriteFactory() {
	return m_d2dWriteFactory;
}

#pragma region Helpers

bool D2DRenderer::CreateFormat(uint64_t fontHash, UINT fontsize, IDWriteTextFormat** format, const wchar_t* fontname, DWRITE_FONT_WEIGHT fw) {
	if (!format)
		return false;
	if (*format)
		return true;

	int fwi = (int)fw;
	if (fwi < 100 || fw > 900)
		return false;

	if (!m_d2dWriteFactory)
		return false;

	int nweight = floor((int)fw / 100.f) - 1;
	int nfw = (nweight + 1) * 100;
	// Protection against infinite loop
	bool already_gone_back = false;

	goto GET_FORMAT;
GO_BACK:
	if (already_gone_back)
		return false;

	already_gone_back = true;

GET_FORMAT:
	std::map<UINT, IDWriteTextFormat**> sizes = cached_formats[fontHash];
	IDWriteTextFormat** t_fmts = sizes[fontsize];
	if (t_fmts) {
		IDWriteTextFormat* tfmt = nullptr;
		if (tfmt = t_fmts[nweight]) {
			*format = tfmt;
			return true;
		}

		IDWriteTextFormat** fmt = &t_fmts[nweight];
		HRESULT hr = m_d2dWriteFactory->CreateTextFormat(
			fontname,
			nullptr,
			(DWRITE_FONT_WEIGHT)nfw,
			DWRITE_FONT_STYLE_NORMAL,
			DWRITE_FONT_STRETCH_NORMAL,
			fontsize,
			L"",
			fmt
		);

		if (FAILED(hr)) {
			*fmt = nullptr;
			return false;
		}

		*format = *fmt;
		return true;
	}

	IDWriteTextFormat** formats = (IDWriteTextFormat**)calloc(9, sizeof(IDWriteTextFormat*));
	if (!formats)
		return false;

	cached_formats[fontHash][fontsize] = formats;
	goto GO_BACK;
}

void D2DRenderer::ClearFormatCache() {

}

#pragma endregion
