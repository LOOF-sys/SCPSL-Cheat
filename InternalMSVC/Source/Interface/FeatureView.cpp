#include "../Source.hpp"
#include <algorithm>

#define FONT_SIZE 16
#define SIDE_PADDING 10
#define PADDING_BETWEEN_FTS 2.5f
#define PADDING_BETWEEN_AUDIOS 10
#define OFFSET_FROM_BOTTOM 2

struct ViewEntry {
	IDWriteTextLayout* Name = nullptr;
	IDWriteTextLayout* Status = nullptr;
};
struct AudioEntry {
	IDWriteTextLayout* Name = nullptr;
	float width = 0;
};
struct OrderingData {
	float x;
	float y;

	float width;
	float nameWidth;
	float height;

	ViewEntry* entry;
};

bool FeatureView::Visible = true;
bool FeatureView::ShowAudio = true;

static std::map<Feature*, ViewEntry*> features;
static std::map<AudioFeature*, AudioEntry*> audioFeatures;
static float audioWidth = 0.f;

static IDWriteTextFormat* txtFormat = nullptr;
static IDWriteTextFormat* txtFormatBold = nullptr;

static Color* NameColor = nullptr;
static Color* StatusColor = nullptr;
static Color* BgColor = nullptr;
static Color* BorderColor = nullptr;

bool FeatureView::FVInit() {
	NameColor = Color32::ToNormal(255, 255, 255);
	StatusColor = Color32::ToNormal(90, 90, 90);
	BgColor = Color32::ToNormal(30, 30, 30);
	BorderColor = Color32::ToNormal(150, 32, 200);

	if (!D2DRenderer::CreateFormat(L"Verdana", FONT_SIZE, &txtFormat, DWRITE_FONT_WEIGHT_NORMAL)) {
#if !PRODUCTION
		logger->Error("[FV_Init]: Failed to create format");
#else
		logger->Error("[0xA_1]: 0x1");
#endif
		return false;
	}
	if (!D2DRenderer::CreateFormat(L"Verdana", FONT_SIZE, &txtFormatBold, DWRITE_FONT_WEIGHT_BOLD)) {
#if !PRODUCTION
		logger->Error("[FV_Init]: Failed to create format");
#else
		logger->Error("[0xA_1]: 0x2");
#endif
		return false;
	}

	return true;
}
void FeatureView::InitResources(CustomRenderTarget* rt) {
	IDWriteFactory* fac = D2DRenderer::GetWriteFactory();
	if (!fac) {
#if !PRODUCTION
		logger->Error("[FV_Init]: Factory does not exist!");
#else
		logger->Error("[0xA_2]: 0x1");
#endif
		return;
	}

	size_t fcnt = 0;
	Feature** fts = FeatureManager::GetFeatures(&fcnt);
	D2D1_SIZE_F size = rt->GetSize();

	for (size_t i = 0; i < fcnt; i++) {
		Feature* ft = fts[i];
		if (!ft->ShowInList())
			continue;

		ViewEntry* entry = new ViewEntry();
		features[ft] = entry;

		// Name
		{
			wchar_t* name = (wchar_t*)ft->Name();
			HRESULT hr = fac->CreateTextLayout(
				name,
				Functions::wstrlen(name, 64),
				txtFormat,
				size.width,
				size.height,
				&entry->Name
			);
			if (FAILED(hr)) {
#if !PRODUCTION
				logger->Error("[FV_Init]: CTL failed");
#else
				logger->Error("[0xA_2]: 0x2");
#endif
				delete entry;
				features.erase(ft);
				return;
			}
		}

		// Status
		{
			bool hasStatus = false;
			wchar_t* status = (wchar_t*)ft->Status(&hasStatus);
			if (!hasStatus)
				continue;

			// We dont need to check if CTL failed as the previous one didn't
			fac->CreateTextLayout(
				status,
				Functions::wstrlen(status, 128),
				txtFormatBold,
				size.width,
				size.height,
				&entry->Status
			);
		}
	}

	// We can precaculate the whole audio section as its not really dynamic in size
	size_t acnt = 0;
	AudioFeature** afts = AudioManager::GetFeatures(&acnt);

	audioWidth = PADDING_BETWEEN_AUDIOS;
	for (size_t i = 0; i < acnt; i++) {
		AudioFeature* ft = afts[i];

		AudioEntry* entry = new AudioEntry();
		audioFeatures[ft] = entry;

		wchar_t* name = (wchar_t*)ft->Name();
		// Again we can skip a failed check, as if it would fail we would have been out already
		fac->CreateTextLayout(
			name,
			Functions::wstrlen(name, 64),
			txtFormat,
			size.width,
			size.height,
			&entry->Name
		);

		DWRITE_TEXT_METRICS m{ 0 };
		entry->Name->GetMetrics(&m);
		audioWidth += (entry->width = m.width) + PADDING_BETWEEN_AUDIOS;
	}
	audioWidth /= 2.f;
}

bool compareOrdData(OrderingData f, OrderingData s) {
	return f.width > s.width;
}
void FeatureView::Render(CustomRenderTarget* rt, UINT w, UINT h) {
	if (!Visible)
		return;

	IDWriteFactory* fac = D2DRenderer::GetWriteFactory();

#pragma region Features

	std::vector<OrderingData> order;
	for (std::map<Feature*, ViewEntry*>::iterator it = features.begin(); it != features.end(); it++) {
		Feature* ft = it->first;
		if (!ft->IsActive)
			continue;

		ViewEntry* entry = it->second;

		IDWriteTextLayout* name = entry->Name;
		IDWriteTextLayout* status = entry->Status;

		if (ft->StatusUpdated()) {
			status->Release();

			bool b = false;
			wchar_t* cstatus = (wchar_t*)ft->Status(&b);
			fac->CreateTextLayout(
				cstatus,
				Functions::wstrlen(cstatus, 128),
				txtFormatBold,
				w,
				h,
				&status
			);
			entry->Status = status;
		}

		OrderingData ord = OrderingData();
		ord.x = w - SIDE_PADDING;
		ord.entry = entry;

		DWRITE_TEXT_METRICS m{ 0 };
		name->GetMetrics(&m);
		ord.x -= (ord.nameWidth = m.width);
		ord.height = m.height;

		if (status) {
			status->GetMetrics(&m);
			ord.x -= m.width + 5; // Add padding between Name & Status
		}

		ord.width = w - ord.x;
		order.push_back(ord);
	}

	if (order.size() != 0) {
		// Sort the features so we create a nice longest to shortest list
		std::sort(order.begin(), order.end(), compareOrdData);

		float startX = -1;
		float endY = 0;

		ID2D1PathGeometry* pathGeometry = nullptr;
		D2DRenderer::GetD2DFactory()->CreatePathGeometry(&pathGeometry);

		ID2D1GeometrySink* outline = nullptr;
		pathGeometry->Open(&outline);

		float posY = 0;
		for (OrderingData data : order) {
			if (startX == -1)
				outline->BeginFigure(
					D2D1::Point2F(
						startX = data.x - SIDE_PADDING,
						0
					),
					D2D1_FIGURE_BEGIN_HOLLOW
				);

			data.y = posY + PADDING_BETWEEN_FTS;
			endY = posY = data.y + data.height;

			float nw = data.nameWidth;
			float he = data.height;
			ViewEntry* entry = data.entry;

			D2D1_POINT_2F origin = D2D1::Point2F(data.x, data.y);
			outline->AddLine(D2D1::Point2F(
				data.x - SIDE_PADDING,
				data.y + OFFSET_FROM_BOTTOM
			));
			outline->AddLine(D2D1::Point2F(
				data.x - SIDE_PADDING,
				data.y + data.height + PADDING_BETWEEN_FTS + OFFSET_FROM_BOTTOM
			));

			rt->DrawTextLayout(origin, entry->Name, NameColor->GetBrush(rt));
			if (entry->Status) {
				origin.x += 5 + nw;
				rt->DrawTextLayout(origin, entry->Status, StatusColor->GetBrush(rt));
			}
		}

		outline->AddLine(D2D1::Point2F(w, endY + PADDING_BETWEEN_FTS + OFFSET_FROM_BOTTOM));
		outline->EndFigure(D2D1_FIGURE_END_OPEN);
		outline->Close();
		
		rt->DrawGeometry(pathGeometry, BorderColor->GetBrush(rt), 4);
		outline->Release();
		pathGeometry->Release();
	}

#pragma endregion

	if (!ShowAudio)
		return;

#pragma region Audio

	static const float borderSize = 6.f / 2.f;
	static const float viewHeight = 50.f;
	static const float textOffset = FONT_SIZE / 2.f;
	float centerX = w / 2.f;

	D2D1_RECT_F box = D2D1::RectF(
		centerX - (borderSize + audioWidth), 
		h - viewHeight, 
		centerX + audioWidth + borderSize, 
		h + borderSize
	);
	rt->FillRectangle(box, BgColor->GetBrush(rt));
	rt->DrawRectangle(box, BorderColor->GetBrush(rt), borderSize * 2);

	D2D1_POINT_2F origin = D2D1::Point2F(
		box.left + PADDING_BETWEEN_AUDIOS + borderSize,
		box.top + ((box.bottom - box.top) / 2) - (textOffset + borderSize)
	);
	for (std::map<AudioFeature*, AudioEntry*>::iterator it = audioFeatures.begin(); it != audioFeatures.end(); it++) {
		AudioFeature* ft = it->first;
		AudioEntry* entry = it->second;

		Color* col = NameColor;
		if (ft->Active())
			col = BorderColor;

		rt->DrawTextLayout(origin, entry->Name, col->GetBrush(rt));
		origin.x += entry->width + PADDING_BETWEEN_AUDIOS;
	}

#pragma endregion
}

void FeatureView::DestroyResources() {
	if (NameColor)
		NameColor->InvalidateBrushes();
	if (StatusColor)
		StatusColor->InvalidateBrushes();
	if (BgColor)
		BgColor->InvalidateBrushes();
	if (BorderColor)
		BorderColor->InvalidateBrushes();

	// Clears the TextLayouts and frees the entries
	// this step should not really be needed but its better to do
	// will cause longer switch/load times but with lesser chance of a memory leak
	for (std::map<Feature*, ViewEntry*>::iterator it = features.begin(); it != features.end(); it++) {
		ViewEntry* entry = it->second;
		if (!entry)
			continue;

		if (entry->Name)
			entry->Name->Release();
		if (entry->Status)
			entry->Status->Release();

		delete entry;
	}
	features.clear();

	for (std::map<AudioFeature*, AudioEntry*>::iterator it = audioFeatures.begin(); it != audioFeatures.end(); it++) {
		AudioEntry* entry = it->second;
		if (!entry)
			continue;

		if (entry->Name)
			entry->Name->Release();

		delete entry;
	}
	audioFeatures.clear();
}
void FeatureView::FVDestroy() {
	DestroyResources();

	if (NameColor) {
		delete NameColor;
		NameColor = nullptr;
	}
	if (StatusColor) {
		delete StatusColor;
		StatusColor = nullptr;
	}
	if (BgColor) {
		delete BgColor;
		BgColor = nullptr;
	}
	if (BorderColor) {
		delete BorderColor;
		BorderColor = nullptr;
	}
}