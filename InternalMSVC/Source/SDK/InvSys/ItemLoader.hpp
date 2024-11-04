#pragma once

class ItemLoader {
public:
	static Il2CppWrapClass* GetClass();

	static ItemBase* GetItemByType(int type);
};