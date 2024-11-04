#pragma once

class ItemBase : public Component {
public:
	static Il2CppWrapClass* GetClass();

	ItemDescriptionType GetDescType(); // VTbl func
	ItemCategory GetCategory();
	int GetItemType();
	// returns false if the item is not a firearm
	bool GetFirearmStatus(FirearmStatus* status); // VTbl func

	void* GetIcon();
};