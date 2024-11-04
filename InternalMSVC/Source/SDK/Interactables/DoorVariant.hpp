#pragma once

class DoorVariant : public NetworkBehaviour {
public:
	static Il2CppWrapClass* GetClass();

	static HashSet* GetAllDoors();
	void ToggleColliders(bool canPass); // If set to true the player can pass through the door
};