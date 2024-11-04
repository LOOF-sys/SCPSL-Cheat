#include "../../Source.hpp"

static Il2CppWrapClass* m_cKlass = nullptr;

Il2CppWrapClass* ItemLoader::GetClass() {
	if (m_cKlass)
		return m_cKlass;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return nullptr;

	m_cKlass = img->GetClass(I2CHS("InventorySystem"), I2CHS("InventoryItemLoader"));
	return m_cKlass;
}

ItemBase* ItemLoader::GetItemByType(int type) {
	typedef Dictionary* (__fastcall* fGetItems)();
	static fGetItems get = nullptr;

	if (!get) {
		auto k = GetClass()->GetProperty(I2CHS("AvailableItems"));
		if (!k)
			return nullptr;

		get = ((Il2CppWrapMethod*)k->get)->GetAs<fGetItems>();
	}

	static Dictionary* items = nullptr; // Doing it by calling the get, so if the items aren't loaded already we load them
	if (!items) {
		items = get();
		if (!items)
			return nullptr;
	}
	
	ItemBase* item = nullptr;
	if (!items->TryGetValue<int, ItemBase*>(type, &item)) {
		return nullptr;
	}

	return item;
}