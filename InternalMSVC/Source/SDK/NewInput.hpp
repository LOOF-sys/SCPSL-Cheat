#pragma once

enum ActionName : uint32_t
{
	ActionName_Shoot,
	ActionName_Zoom,
	ActionName_Jump,
	ActionName_Interact,
	ActionName_Inventory,
	ActionName_Reload,
	ActionName_Run,
	ActionName_VoiceChat,
	ActionName_Sneak,
	ActionName_MoveForward,
	ActionName_MoveBackward,
	ActionName_MoveLeft,
	ActionName_MoveRight,
	ActionName_PlayerList,
	ActionName_CharacterInfo,
	ActionName_RemoteAdmin,
	ActionName_ToggleFlashlight,
	ActionName_AltVoiceChat,
	ActionName_Noclip,
	ActionName_GameConsole,
	ActionName_InspectItem = 21,
	ActionName_RevolverCockHammer,
	ActionName_ThrowItem,
	ActionName_HideGUI = 27,
	ActionName_NoClipFogToggle,
	ActionName_PauseMenu = 30,
	ActionName_DebugLogMenu,
	ActionName_Scp079FreeLook,
	ActionName_Scp079LockDoor,
	ActionName_Scp079UnlockAll,
	ActionName_Scp079Blackout,
	ActionName_Scp079Lockdown,
	ActionName_Scp079PingLocation,
	ActionName_Scp079BreachScanner
};

class NewInput {
public:
	static Il2CppWrapClass* GetClass();

	static uint32_t GetKey(ActionName action, uint32_t fallback = 0);
};