#pragma once

typedef void(__stdcall* fOnStateChange)(bool state);

class Keybind {
public:
	struct Keys
	{
	public:
		enum Key {
			None = 0,

			LButton = 1,
			RButton = 2,
			Middle = 4,
			Mouse4 = 5,
			Mouse5 = 6,

			// Control keys
			Backspace = 8,
			Tab = 9,
			Return = 13,
			Shift = 16,
			Control = 17,
			Alt = 18,
			Capslock = 20,
			Escape = 27,

			Space = 32,
			PageUp = 33,
			PageDown,
			End,
			Home,

			Insert = 45,
			Delete = 46,

			// Arrows
			Left = 37,
			Up = 38,
			Right = 39,
			Down = 40,

			// Top num keys
			Zero = 48,
			One = 49,
			Two,
			Three,
			Four,
			Five,
			Six,
			Seven,
			Eight,
			Nine,
			
			// Normal characters
			A = 65,
			B = 66,
			C,
			D,
			E,
			F, 
			G, 
			H, 
			I, 
			J, 
			K, 
			L, 
			M, 
			N, 
			O, 
			P, 
			Q, 
			R, 
			S, 
			T, 
			U,
			V, 
			W, 
			X, 
			Y, 
			Z,

			// Num pad
			NumZero = 96,
			NumOne = 97,
			NumTwo,
			NumThree,
			NumFour,
			NumFive,
			NumSix,
			NumSeven,
			NumEight,
			NumNine,
			Mul,
			Add,

			Sub = 109,
			Dot = 110,
			Div = 111,

			// function keys
			F1 = 112,
			F2 = 113,
			F3,
			F4,
			F5,
			F6,
			F7,
			F8,
			F9,
			F10,
			F11,
			F12,
			F13,
			F14,
			F15,
			F16,
			F17,
			F18,
			F19,
			F20,
			F21,
			F22,
			F23,
			F24,

			// Toggle keys
			NumLock = 144,
			ScrollLock = 145
		};
	};
	enum KeybindState : int {
		KS_Hold,
		KS_Toggle,
		KS_Always
	};

	static bool onWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

	/*
		alias - The name of the keybind for easier config support
		key - The default key used by this keybind, this key can be changed
		state - The keybind use state, indicates if the keybind is a hold, toggle or always type
		[defActivation] - This sets the default value of the keybind, This should only be used for toggles
	*/
	static Keybind* CreateKeybind(const char* alias, int key, KeybindState state, bool defActivation = false);

	static const char* KeyToStringStatic(int key); // Converts the Key enum to a name
	const char* KeyToString() { return Keybind::KeyToStringStatic(m_iKey); } // Does the same thing as the above
	const char* StateToString();
	const char* GetAlias();

	void LinkTo(bool* target); // Links this keybind to a target bool
	bool IsKeybindActive(); // Returns true if the keybind is active

	bool IsRebinding = false;
	bool IsStateWindowOpen = false;
	bool DisableAlways = false;
	fOnStateChange OnStateChangeFunc = nullptr;
	KeybindState KeyState = KeybindState::KS_Hold; // The type the keybind uses

private:
	Keybind(const char* alias, int key, KeybindState state, bool defValue); // Creates a new keybind
		
	void KeybindUpdate(int key, bool keyDown = false); // Should be called when a key that is binded to this keybind is pressed/released or when this keybind has changed the KeybindState/Key
	BYTE* SerializeKeybind(); // Serializes the keybind data

	static uint64_t wndProcID; // WndProc hook id
	static std::vector<Keybind*> m_keybinds; // a track list for the keybinds

	const char* m_sAlias = nullptr; // Alias used for configs
	int m_iKey = 0; // The key used in this keybind
	int m_iPrevKey = 0; // The key used for this keybind before the latest change

	bool* m_bpLinkTarget = nullptr; // The link target to use
	bool m_bValue = false; // The current value of the keybind
};