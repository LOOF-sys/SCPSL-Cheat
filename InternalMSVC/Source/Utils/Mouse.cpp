#include "../Source.hpp"

bool Mouse::IsMouseEvent = false;
bool Mouse::IsMouseInteraction = false;

UINT Mouse::CurX = 0;
UINT Mouse::CurY = 0;

Mouse::MouseButton Mouse::Button = Mouse::None;
bool Mouse::Pressed = false;
bool Mouse::Released = false;

bool Mouse::IsDoubleClick = false;
bool Mouse::IsShiftHeld = false;
bool Mouse::IsControlHeld = false;

void Mouse::ProcessData(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	Pressed = false;
	Released = false;

	IsDoubleClick = false;

	switch (uMsg)
	{
		case WM_LBUTTONDOWN:
		case WM_RBUTTONDOWN:
		case WM_MBUTTONDOWN:
		case WM_XBUTTONDOWN:
			Pressed = true;
			break;

		case WM_LBUTTONUP:
			Button = Left;
			Released = true;
			break;
		case WM_RBUTTONUP:
			Button = Right;
			Released = true;
			break;
		case WM_MBUTTONUP:
			Button = Middle;
			Released = true;
			break;
		case WM_XBUTTONUP:
			Button = HIWORD(wParam) == 1 ? Mouse4 : Mouse5;
			Released = true;
			break;

		case WM_LBUTTONDBLCLK:
		case WM_RBUTTONDBLCLK:
		case WM_MBUTTONDBLCLK:
		case WM_XBUTTONDBLCLK:
			IsDoubleClick = true;
			break;
			
		case WM_MOUSEMOVE:
			break;

		default:
			IsMouseEvent = false;
			IsMouseInteraction = false;
			return;
	}

	IsMouseEvent = true;
	IsMouseInteraction = Pressed || Released || IsDoubleClick;

	CurX = LOWORD(lParam);
	CurY = HIWORD(lParam);

	if ((wParam & MK_LBUTTON) == MK_LBUTTON)
		Button = Left;
	else if ((wParam & MK_RBUTTON) == MK_RBUTTON)
		Button = Right;
	else if ((wParam & MK_MBUTTON) == MK_MBUTTON)
		Button = Middle;
	else if ((wParam & MK_XBUTTON1) == MK_XBUTTON1)
		Button = Mouse4;
	else if ((wParam & MK_XBUTTON2) == MK_XBUTTON2)
		Button = Mouse5;
	else if (!Released)
		Button = None;

	if ((wParam & MK_SHIFT) == MK_SHIFT)
		IsShiftHeld = true;
	else if ((wParam & MK_CONTROL) == MK_CONTROL)
		IsControlHeld = true;
	else {
		IsShiftHeld = false;
		IsControlHeld = false;
	}
}
const char* Mouse::GetButtonName(MouseButton btn) {
	switch (btn)
	{
		case Mouse::Left:
			return "Left";
		case Mouse::Right:
			return "Right";
		case Mouse::Middle:
			return "Middle";
		case Mouse::Mouse4:
			return "Mouse4";
		case Mouse::Mouse5:
			return "Mouse5";
		case Mouse::None:
		default:
			return "None";
	}
}