#include "../Source.hpp"

#pragma region Custom render target

Camera* m_crtCamera = nullptr;

//TODO: CreateGradient
bool CustomRenderTarget::CreateFormat(const wchar_t* font, UINT fontSize, IDWriteTextFormat** format, DWRITE_FONT_WEIGHT fw) {
	if (!format)
		return false;

	// Check if format is already set
	if (*format)
		return true;

	IDWriteFactory* fac = D2DUtils::GetWriteFactory();
	if (!fac)
		return false;

	HRESULT hr = fac->CreateTextFormat(
		font,
		nullptr,
		fw,
		DWRITE_FONT_STYLE_NORMAL,
		DWRITE_FONT_STRETCH_NORMAL,
		fontSize,
		L"",
		format
	);
	if (FAILED(hr)) {
		*format = nullptr;
		return false;
	}

	return true;
}
void CustomRenderTarget::CalcTextSize(const wchar_t* str, IDWriteTextFormat* format, IDWriteTextLayout** layout, DWRITE_TEXT_METRICS* out) {
	if (!format)
		return;

	// No need to check if its null as format must exist
	IDWriteFactory* fac = D2DUtils::GetWriteFactory();

	IDWriteTextLayout* llayout = nullptr;
	if (!layout || !*layout) {
		HRESULT hr = fac->CreateTextLayout(str, Functions::wstrlen((wchar_t*)str, 1024), format, 1920, 1080, &llayout);
		if (FAILED(hr))
			return;

		if (layout)
			*layout = llayout;
	}
	else llayout = *layout;

	llayout->GetMetrics(out);
}

void CustomRenderTarget::UpdateCamera() {
	if (Camera::GetMain())
		m_crtCamera = Camera::GetMain();
	else m_crtCamera = Camera::GetCurrent();
}
Camera* CustomRenderTarget::GetCamera() {
	return m_crtCamera;
}

#pragma endregion

IDXGISurface* m_d2dSurface = nullptr;
ID2D1Factory* m_d2dFactory = nullptr;
IDWriteFactory* m_d2dWriteFactory = nullptr;
CustomRenderTarget* m_d2dRenderTarget = nullptr;

__forceinline HRESULT CreateFactoryAndRenderTarget(IDXGISurface* surf) {
	HRESULT hr = S_OK;

	if (!m_d2dFactory) {
		hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_MULTI_THREADED, &m_d2dFactory);
		if (FAILED(hr)) {
#if !PRODUCTION
			logger->Error("Failed to create d2d factory");
#else
			logger->Error("[0x3]: 0x7");
#endif // !PRODUCTION

			return -1;
		}
	}

	if (!m_d2dRenderTarget) {
		if (!surf) {
			return -2;
		}

		float dpiX = 0, dpiY = 0;
		//m_d2dFactory->GetDesktopDpi(&dpiX, &dpiY);
		dpiX = dpiY = GetDpiForWindow(_g->GetWindow());

		D2D1_RENDER_TARGET_PROPERTIES props = D2D1::RenderTargetProperties(
			D2D1_RENDER_TARGET_TYPE_DEFAULT,
			D2D1::PixelFormat(DXGI_FORMAT_UNKNOWN, D2D1_ALPHA_MODE_PREMULTIPLIED),
			dpiX,
			dpiY
		);

		hr = m_d2dFactory->CreateDxgiSurfaceRenderTarget(
			surf,
			&props,
			(ID2D1RenderTarget**)&m_d2dRenderTarget
		);

		if (FAILED(hr)) {
			return -3;
		}
	}

	return hr;
}

bool initedRenders = false;
bool D2DUtils::D2DPresent(IDXGISwapChain* swap, UINT sync, UINT flags) {
	if (!m_d2dSurface) {
		HRESULT res = swap->GetBuffer(0, IID_PPV_ARGS(&m_d2dSurface));

		if (FAILED(res)) {
#if !PRODUCTION
			logger->Error("Failed to get surface");
#else
			logger->Error("[0x3]: 0x8");
#endif // !PRODUCTION

			return false;
		}
	}

	if (FAILED(CreateFactoryAndRenderTarget(m_d2dSurface))) {
		return false;
	}

	D2D1_SIZE_F size = m_d2dRenderTarget->GetSize();

	m_d2dRenderTarget->UpdateCamera();
	m_d2dRenderTarget->BeginDraw();
	m_d2dRenderTarget->SetTransform(D2D1::Matrix3x2F::Identity());

	int W = static_cast<int>(size.width);
	int H = static_cast<int>(size.height);

	if (!initedRenders) {
		FeatureView::Init(m_d2dRenderTarget, W, H);

		initedRenders = true;
	}

	//TODO: Call d2d renders
	ShowLarryExits::Render(m_d2dRenderTarget, W, H);
	PlayerESP::Render(m_d2dRenderTarget, W, H);
	Aimbot::Render(m_d2dRenderTarget, W, H);
	PlayerList::Render(m_d2dRenderTarget, W, H);

	FeatureView::Render(m_d2dRenderTarget, W, H); // Render the HUD as the last item so its on top

	HRESULT hr = m_d2dRenderTarget->EndDraw();

	if (hr == D2DERR_RECREATE_TARGET) {
		m_d2dRenderTarget->Release();
		m_d2dRenderTarget = nullptr;
	}

	return false;
}
bool D2DUtils::D2DWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	if (!m_d2dRenderTarget)
		return false;

	return false;
}

ID2D1Factory* D2DUtils::GetFactory() {
	return m_d2dFactory;
}
IDWriteFactory* D2DUtils::GetWriteFactory() {
	if (m_d2dWriteFactory)
		return m_d2dWriteFactory;

	HRESULT hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(m_d2dWriteFactory), reinterpret_cast<IUnknown**>(&m_d2dWriteFactory));
	if (FAILED(hr))
		return m_d2dWriteFactory = nullptr;

	return m_d2dWriteFactory;
}
CustomRenderTarget* D2DUtils::GetRenderTarget() {
	return m_d2dRenderTarget;
}

void D2DUtils::InvalidateSurface() {
	if (m_d2dRenderTarget) {
		m_d2dRenderTarget->Release();
		m_d2dRenderTarget = nullptr;
	}

	if (m_d2dSurface) {
		m_d2dSurface->Release();
		m_d2dSurface = nullptr;
	}
}