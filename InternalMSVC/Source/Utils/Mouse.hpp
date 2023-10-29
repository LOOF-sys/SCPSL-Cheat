#pragma once

namespace Mouse {
	enum MouseButton {
		None,

		Left = 1, 
		Right = 2,
		Middle = 4,
		Mouse4 = 5,
		Mouse5 = 6
	};

	extern bool IsMouseEvent;
	extern bool IsMouseInteraction;

	extern UINT CurX;
	extern UINT CurY;

	extern MouseButton Button;
	extern bool Pressed;
	extern bool Released;

	extern bool IsDoubleClick;
	extern bool IsShiftHeld;
	extern bool IsControlHeld;

	void ProcessData(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
	const char* GetButtonName(MouseButton btn);
}