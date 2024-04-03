#pragma once

class ItemBase;
struct ItemIdentifier;

class Inventory : public NetworkBehaviour {
public:
	static Il2CppWrapClass* GetClass();

	ItemBase* GetCurrentItem();
	ItemIdentifier GetNetworkItem();
};