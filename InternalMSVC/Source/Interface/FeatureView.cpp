#include "../Source.hpp"

#include <algorithm>

#define FONT_SIZE 16
#define SIDE_PADDING 10
#define PADDING_BETWEEN_FTS 2.5f
#define PADDING_BETWEEN_AUDIOS 10

struct ViewEntry {
public:
	IDWriteTextLayout* Name = nullptr;
	IDWriteTextLayout* Status = nullptr;
};
struct AudioEntry {
public:
	IDWriteTextLayout* Name = nullptr;
	float width = 0; // This exists to make rendering faster (we dont need to call GetMetrics twice)
};
struct OrderingData {
public:
	float x;
	float y;

	float width = 0;
	float nameWidth = 0;
	float height = 0;

	ViewEntry* entry = nullptr;
};

bool FeatureView::Visible = true;
bool FeatureView::ShowAudio = true;

static std::map<Feature*, ViewEntry*> features;
static std::map<AudioFeature*, AudioEntry*> audioFeatures;
static float audioWidth = 0.f;

static Color* NameColor = nullptr;
static Color* StatusColor = nullptr;
static Color* BgColor = nullptr;
static Color* BorderColor = nullptr;

static IDWriteTextFormat* txtFormat = nullptr;
void FeatureView::Init(CustomRenderTarget* rt, UINT w, UINT h) {
	NameColor = Color32::ToNormal(255, 255, 255);
	StatusColor = Color32::ToNormal(90, 90, 90);
	BgColor = Color32::ToNormal(30, 30, 30);
	BorderColor = Color32::ToNormal(150, 32, 200);

	IDWriteFactory* fac = D2DUtils::GetWriteFactory();
	if (!fac) {
#if !PRODUCTION
		logger->Error("[FV]: Factory does not exist!");
#else
		logger->Error("[0x3]: 0x4");
#endif // !PRODUCTION

		return;
	}

	// Text format creation
	{
		HRESULT hr = fac->CreateTextFormat(
			L"Verdana",
			nullptr,
			DWRITE_FONT_WEIGHT_BOLD,
			DWRITE_FONT_STYLE_NORMAL,
			DWRITE_FONT_STRETCH_NORMAL,
			FONT_SIZE,
			L"",
			&txtFormat
		);
		if (FAILED(hr)) {
#if !PRODUCTION
			logger->Error("[FV]: CTF failed");
#else
			logger->Error("[0x3]: 0x5");
#endif // !PRODUCTION

			return;
		}
	}

	size_t ftcnt = 0;
	Feature** fts = FeatureManager::GetFeatures(&ftcnt);

	for (size_t i = 0; i < ftcnt; i++) {
		Feature* ft = fts[i];
		if (!ft->ShowInList())
			continue;

		ViewEntry* entry = new ViewEntry();
		features[ft] = entry;

		// Name
		{
			wchar_t* name = (wchar_t*)ft->Name();
			HRESULT hr = fac->CreateTextLayout(name, Functions::wstrlen(name, 64), txtFormat, w, h, &entry->Name);
			if (FAILED(hr)) {
#if !PRODUCTION
				logger->Error("[FV]: CTL failed");
#else
				logger->Error("[0x3]: 0x6");
#endif // !PRODUCTION

				entry->Name = nullptr;
				return; // Return cause CTL didn't work
			}
		}

		// Status
		{
			bool hasStatus = false;
			wchar_t* status = (wchar_t*)ft->Status(&hasStatus);
			if (!hasStatus)
				continue;

			// No need to check if it was successfull as the previous one didn't fail
			fac->CreateTextLayout(status, Functions::wstrlen(status, 128), txtFormat, w, h, &entry->Status);
		}
	}

	// We can pretty much pre-calculate the whole audio section

	size_t afcnt = 0;
	AudioFeature** afts = AudioManager::GetFeatures(&afcnt);

	audioWidth = PADDING_BETWEEN_AUDIOS;
	for (size_t i = 0; i < afcnt; i++) {
		AudioFeature* ft = afts[i];
		AudioEntry* entry = new AudioEntry();
		audioFeatures[ft] = entry;

		wchar_t* name = (wchar_t*)ft->Name();
		fac->CreateTextLayout(name, Functions::wstrlen(name, 64), txtFormat, w, h, &entry->Name);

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

	IDWriteFactory* wfac = nullptr;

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

			if (!wfac)
				wfac = D2DUtils::GetWriteFactory();

			bool b = false;
			wchar_t* stat = (wchar_t*)ft->Status(&b);
			wfac->CreateTextLayout(stat, Functions::wstrlen(stat, 128), txtFormat, w, h, &entry->Status);
			status = entry->Status;
		}

		OrderingData data = OrderingData();
		float tmpH = 0;
		data.x = w - SIDE_PADDING;
		data.entry = entry;

		DWRITE_TEXT_METRICS m{ 0 };
		name->GetMetrics(&m);
		data.x -= (data.nameWidth = m.width);
		tmpH = m.height;

		if (status) {
			status->GetMetrics(&m);
			data.x -= m.width + 5; // Add padding between Name & Status

			if (tmpH < m.height)
				tmpH = m.height;
		}

		data.height = tmpH;
		data.width = w - data.x;

		order.push_back(data);
	}

	if (order.size() == 0)
		goto AUDIO_DRAWING;

	std::sort(order.begin(), order.end(), compareOrdData); // Sort the data

	// Drawing features
	{
		float startX = -1;
		float endY = 0;

		ID2D1PathGeometry* pathGeometry = nullptr;
		D2DUtils::GetFactory()->CreatePathGeometry(&pathGeometry);

		ID2D1GeometrySink* sink = nullptr;
		pathGeometry->Open(&sink);

		float posY = 0;
		for (OrderingData data : order) {
			if (startX == -1)
				sink->BeginFigure(D2D1::Point2F(startX = data.x - SIDE_PADDING, 0), D2D1_FIGURE_BEGIN_HOLLOW);
			data.y = posY + PADDING_BETWEEN_FTS;
			endY = posY = data.y + data.height;

			float nw = data.nameWidth;
			float he = data.height;
			ViewEntry* entry = data.entry;

			D2D1_POINT_2F origin = D2D1::Point2F(data.x, data.y);
			sink->AddLine(D2D1::Point2F(data.x - SIDE_PADDING, data.y));
			sink->AddLine(D2D1::Point2F(data.x - SIDE_PADDING, data.y + data.height + PADDING_BETWEEN_FTS));

			rt->DrawTextLayout(origin, entry->Name, NameColor->GetBrush(rt));
			if (entry->Status) {
				origin.x += 5 + nw;
				rt->DrawTextLayout(origin, entry->Status, StatusColor->GetBrush(rt));
			}
		}

		sink->AddLine(D2D1::Point2F(w, endY + PADDING_BETWEEN_FTS));
		sink->EndFigure(D2D1_FIGURE_END_OPEN);

		sink->Close();
		rt->DrawGeometry(pathGeometry, BorderColor->GetBrush(rt), 4);
		sink->Release();
		pathGeometry->Release();
	}

#pragma endregion

	AUDIO_DRAWING:

	if (!ShowAudio)
		return;

#pragma region Audio

	const float borderSize = 6.f / 2.f;
	const float viewHeight = 50.f;
	const float textOffset = FONT_SIZE / 2.f;
	float centerX = w / 2.f;

	{
		D2D1_RECT_F box = D2D1::RectF((centerX - audioWidth) - borderSize, h - viewHeight, centerX + audioWidth + borderSize, h + borderSize);
		rt->FillRectangle(box, BgColor->GetBrush(rt));
		rt->DrawRectangle(box, BorderColor->GetBrush(rt), borderSize * 2);

		D2D1_POINT_2F origin = D2D1::Point2F(box.left + PADDING_BETWEEN_AUDIOS + borderSize, box.top + ((box.bottom - box.top) / 2) - (textOffset + borderSize));
		for (std::map<AudioFeature*, AudioEntry*>::iterator it = audioFeatures.begin(); it != audioFeatures.end(); it++) {
			AudioFeature* ft = it->first;
			AudioEntry* entry = it->second;

			IDWriteTextLayout* name = entry->Name;
			Color* col = NameColor;
			if (ft->Active())
				col = BorderColor;

			rt->DrawTextLayout(origin, name, col->GetBrush(rt));
			origin.x += entry->width + PADDING_BETWEEN_AUDIOS;
		}
	}

#pragma endregion
}