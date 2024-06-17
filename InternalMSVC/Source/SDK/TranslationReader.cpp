#include "../Source.hpp"

#pragma region Types & Definitions

struct ItemNameCache {
	Il2CppWrapString* str;
	uint8_t start;
	uint8_t len;
};

#pragma endregion
#pragma region Variables

static Il2CppWrapClass* m_cKlass = nullptr;
static std::map<int, ItemNameCache*> nameCache;

#pragma endregion

Il2CppWrapClass* TranslationReader::GetClass() {
	if (m_cKlass)
		return m_cKlass;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return nullptr;

	m_cKlass = img->GetClass(NS_EMPTY, I2CHS("TranslationReader"));
	return m_cKlass;
}

bool TranslationReader::TryGet(const char* keyName, int idx, Il2CppWrapString** str) {
	static Il2CppWrapMethod* tg = nullptr;
	if (!tg) {
		auto k = GetClass()->GetMethod(I2CHS("TryGet"), Il2CppWrapMethodSig::CreateAsI64(3));
		if (!k)
			return false;

		tg = k;
	}

	typedef bool(__stdcall* fTryGet)(Il2CppWrapString*, int, Il2CppWrapString**, void* unused);
	fTryGet func = tg->GetAs<fTryGet>();

	// Maybe in the future check if the string is interned?
	Il2CppWrapString* key = Il2CppWrapString::New(keyName);
	
	return func(key, idx, str, nullptr);

	// Prob destroy the string?
	// Maybe something like Il2CppWrapString::Free in the future?
}

// Prob should do caching otherwise big performance hit
wchar_t* TranslationReader::GetItemName(int idx, uint32_t* len, bool isType) {
	if (!len)
		return nullptr;
	if (idx < 0)
		goto RET_NONE;

	// Correct the item index cause ammo is not set inside the items.txt
	if (isType) {
		if (idx >= 19) // Shotgun shells
			if (idx == 19)
				goto RET_NONE;
			else idx -= 1; // Correct the index

		if (idx >= 22) // 7.62 ammo
			if (idx == 22)
				goto RET_NONE;
			else idx -= 1; // Correct the index

		if (idx >= 27) // 9mm, 5.56, .44mag
			if (idx >= 27 && idx <= 29)
				goto RET_NONE;
			else idx -= 3; // Correct the index
	}

	goto NORMAL_WAY;

RET_NONE:
	*len = 5;
	return (wchar_t*)L"None";

NORMAL_WAY:
	Il2CppWrapString* str = nullptr;
	if (!TryGet("Items", idx, &str))
		return nullptr;

	ItemNameCache* cache = nameCache[idx];
	if (cache) {
		if (cache->str == str) {
			*len = cache->len;
			return (&cache->str->chars) + cache->start;
		}
	}
	else {
		cache = new ItemNameCache();
		nameCache[idx] = cache;
	}

	wchar_t* cstr = &str->chars;

	size_t nameStart = 0;
	for (; nameStart < str->len; nameStart++) {
		wchar_t c = cstr[nameStart];
		if (c == L'~') {
			nameStart++;
			break;
		}
	}

	if (nameStart + 1 >= str->len)
		return nullptr;

	size_t nameEnd = str->len;
	for (size_t i = nameStart; i < str->len; i++) {
		wchar_t c = cstr[i];
		if (c == L'~') {
			nameEnd = i;
			break;
		}
	}

	cache->str = str;
	cache->start = nameStart;

	*len = cache->len = nameEnd - nameStart;
	return cstr + nameStart;
}