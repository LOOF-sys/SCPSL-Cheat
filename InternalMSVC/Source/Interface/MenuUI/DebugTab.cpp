#include "../../Source.hpp"

#include "TabBase.hpp"
#include "DebugTab.hpp"

#if !PRODUCTION

static DebugFeature* df = nullptr;

void DebugTab::Init() {
	Name = "Debug";

	df = FeatureManager::GetFeature<DebugFeature>();
}

void DebugTab::Draw(DRAW_ARGS) {
	if (ImGui::Button("Attach"))
		i2c_ctx->Attach();
	if (ImGui::Button("Clear caches")) {
		Il2CppWrapClass::Dispose();
		HashSet::ClearCache();
	}

	MenuUI::AddSpacing();

	ImGui::Checkbox("FM Debug", &FeatureManager::debugMode);
	MenuUI::AddSubSpacing();
	ImGui::Checkbox("AM Debug", &AudioManager::debugMode);

	MenuUI::AddSpacing();

	static Aimbot* aim = FeatureManager::GetFeature<Aimbot>();
	ImGui::Checkbox("Aim debug", &aim->debugMode);
	MenuUI::AddSubSpacing();
	ImGui::SliderFloat("Len", &aim->angleLen, 1, 50);

	MenuUI::AddSpacing();

	ImGui::Checkbox("Turn off icons", &MenuUI::turnOffIcons);

	MenuUI::AddSpacing();

	if (ImGui::Button("Trans thing")) {
		/*Il2CppWrapString* str = nullptr;
		bool succ = TranslationReader::TryGet("Items", 13, &str);
		std::cout << "Succ: " << (succ ? "True" : "False") << std::endl;
		if (succ) {
			char* name = str->GetStringAnsi(true);
			std::cout << "Item: " << name << std::endl;
			delete[] name;
		}*/

		uint32_t item1len = 0;
		wchar_t* item1 = TranslationReader::GetItemName(13, &item1len);
		if (item1) {
			std::cout << "Item1 about" << std::endl;

			char* citem1 = new char[item1len + 1];
			memset(citem1, 0, item1len + 1);

			for (size_t i = 0; i < item1len; i++)
				citem1[i] = (char)item1[i] & 0xFF;

			std::cout << "Item1: " << citem1 << std::endl;
			delete[] citem1;
		}

		uint32_t item2len = 0;
		wchar_t* item2 = TranslationReader::GetItemName(16, &item2len);
		if (item2) {
			std::cout << "Item2 about" << std::endl;

			char* citem2 = new char[item2len + 1];
			memset(citem2, 0, item2len + 1);

			for (size_t i = 0; i < item2len; i++)
				citem2[i] = (char)item2[i] & 0xFF;

			std::cout << "Item2: " << citem2 << std::endl;
			delete[] citem2;
		}
	}
	//ImGui::Checkbox("Spam me", &df->Spam);
}

#endif