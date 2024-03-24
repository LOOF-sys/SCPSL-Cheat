#include "../Source.hpp"

uint64_t Keybind::wndProcID = 0;
std::vector<Keybind*> Keybind::m_keybinds;

bool Keybind::onWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	switch (uMsg)
	{
		case WM_KEYDOWN:
		case WM_SYSKEYDOWN:
		case WM_KEYUP:
		case WM_SYSKEYUP:
			break;
		default:
		{
			Mouse::ProcessData(hWnd, uMsg, wParam, lParam);
			if (Mouse::IsMouseInteraction)
				break;

			return false;
		}
	}

	WORD vk = 0;
	BOOL isKeyReleased = FALSE;

	if (Mouse::IsMouseInteraction) {
		vk = (WORD)Mouse::Button;
		isKeyReleased = Mouse::Released ? TRUE : FALSE;
	}
	else {
		vk = LOWORD(wParam); // Gets the virtual key code
		WORD keyFlags = HIWORD(lParam); // Gets the key flags

		BOOL isRepeatedKey = (keyFlags & KF_REPEAT) == KF_REPEAT; // Gets if the key is repeated
		isKeyReleased = (keyFlags & KF_UP) == KF_UP; // Gets if the key was released

		if (isRepeatedKey == TRUE && !isKeyReleased)
			return false; // Return if the key is repeated
	}

	/*char* keycode = new char[3];
	_itoa(vk, keycode, 10);
	logger->Log((std::string("Keycode: ") + keycode + " Keyname: " + KeyToStringStatic(vk) + " isRelease: " + (isKeyReleased == TRUE ? "Yes" : "No")).c_str());*/

	for (Keybind* keybind : m_keybinds)
		if (keybind != nullptr)
			keybind->KeybindUpdate(vk, isKeyReleased == FALSE);

	return false;
}

#pragma region Static functions

Keybind* Keybind::CreateKeybind(const char* alias, int key, KeybindState state, bool defActivation) {
	Keybind* keybind = new Keybind(alias, key, state, defActivation); // Create a new keybind
	m_keybinds.push_back(keybind); // Add the keybind to a track list

	return keybind; // return the created keybind
}

const char* Keybind::KeyToStringStatic(int key) {
	//TODO: Xor all of these key names
	switch (key)
	{
		case Keys::None:
			return "None";

		case Keys::LButton:
			return "LButton";
		case Keys::RButton:
			return "RButton";
		case Keys::Middle:
			return "Middle";
		case Keys::Mouse4:
			return "Mouse4";
		case Keys::Mouse5:
			return "Mouse5";

		case Keys::Backspace:
			return "Backspace";
		case Keys::Tab:
			return "Tab";
		case Keys::Return:
			return "Return";
		case Keys::Shift:
			return "Shift";
		case Keys::Control:
			return "Control";
		case Keys::Alt:
			return "Alt";
		case Keys::Capslock:
			return "Capslock";
		case Keys::Escape:
			return "Escape";

		case Keys::Space:
			return "Space";
		case Keys::PageUp:
			return "PageUp";
		case Keys::PageDown:
			return "PageDown";
		case Keys::End:
			return "End";
		case Keys::Home:
			return "Home";

		case Keys::Insert:
			return "Insert";
		case Keys::Delete:
			return "Delete";

		case Keys::Left:
			return "ArrLeft";
		case Keys::Up:
			return "ArrUp";
		case Keys::Right:
			return "ArrRight";
		case Keys::Down:
			return "ArrDown";

		case Keys::Zero:
			return "Zero";
		case Keys::One:
			return "One";
		case Keys::Two:
			return "Two";
		case Keys::Three:
			return "Three";
		case Keys::Four:
			return "Four";
		case Keys::Five:
			return "Five";
		case Keys::Six:
			return "Six";
		case Keys::Seven:
			return "Seven";
		case Keys::Eight:
			return "Eight";
		case Keys::Nine:
			return "Nine";

		case Keys::A:
			return "A";
		case Keys::B:
			return "B";
		case Keys::C:
			return "C";
		case Keys::D:
			return "D";
		case Keys::E:
			return "E";
		case Keys::F:
			return "F";
		case Keys::G:
			return "G";
		case Keys::H:
			return "H";
		case Keys::I:
			return "I";
		case Keys::J:
			return "J";
		case Keys::K:
			return "K";
		case Keys::L:
			return "L";
		case Keys::M:
			return "M";
		case Keys::N:
			return "N";
		case Keys::O:
			return "O";
		case Keys::P:
			return "P";
		case Keys::Q:
			return "Q";
		case Keys::R:
			return "R";
		case Keys::S:
			return "S";
		case Keys::T:
			return "T";
		case Keys::U:
			return "U";
		case Keys::V:
			return "V";
		case Keys::W:
			return "W";
		case Keys::X:
			return "X";
		case Keys::Y:
			return "Y";
		case Keys::Z:
			return "Z";

		case Keys::NumZero:
			return "0";
		case Keys::NumOne:
			return "1";
		case Keys::NumTwo:
			return "2";
		case Keys::NumThree:
			return "3";
		case Keys::NumFour:
			return "4";
		case Keys::NumFive:
			return "5";
		case Keys::NumSix:
			return "6";
		case Keys::NumSeven:
			return "7";
		case Keys::NumEight:
			return "8";
		case Keys::NumNine:
			return "9";
		case Keys::Mul:
			return "*";
		case Keys::Add:
			return "+";
		case Keys::Sub:
			return "-";
		case Keys::Dot:
			return ",";
		case Keys::Div:
			return "/";

		case Keys::F1:
			return "F1";
		case Keys::F2:
			return "F2";
		case Keys::F3:
			return "F3";
		case Keys::F4:
			return "F4";
		case Keys::F5:
			return "F5";
		case Keys::F6:
			return "F6";
		case Keys::F7:
			return "F7";
		case Keys::F8:
			return "F8";
		case Keys::F9:
			return "F9";
		case Keys::F10:
			return "F10";
		case Keys::F11:
			return "F11";
		case Keys::F12:
			return "F12";
		case Keys::F13:
			return "F13";
		case Keys::F14:
			return "F14";
		case Keys::F15:
			return "F15";
		case Keys::F16:
			return "F16";
		case Keys::F17:
			return "F17";
		case Keys::F18:
			return "F18";
		case Keys::F19:
			return "F19";
		case Keys::F20:
			return "F20";
		case Keys::F21:
			return "F21";
		case Keys::F22:
			return "F22";
		case Keys::F23:
			return "F23";
		case Keys::F24:
			return "F24";

		case Keys::NumLock:
			return "NumLock";
		case Keys::ScrollLock:
			return "ScrollLock";

		default:
			return "Unknown";
	}
}

#pragma endregion

#pragma region Instance functions

// ctor
Keybind::Keybind(const char* alias, int key, KeybindState state, bool defValue) {
	m_sAlias = alias;
	m_iKey = key;
	KeyState = state;

	if (state == KS_Toggle) {
		m_bValue = defValue;
		return;
	}
	m_bValue = false;
}

const char* Keybind::StateToString() {
	switch (KeyState)
	{
	case Keybind::KS_Hold:
		return "HOLD";
	case Keybind::KS_Toggle:
		return "TOGGLE";
	case Keybind::KS_Always:
		return "ALWAYS";
	default:
		return "UNKNOW";
	}
}
const char* Keybind::GetAlias() {
	return this->m_sAlias;
}

// Keybind activation state
void Keybind::LinkTo(bool* target) {
	m_bpLinkTarget = target;
	*target = IsKeybindActive();
}
bool Keybind::IsKeybindActive() {
	if (KeyState == KS_Always)
		return true;

	return m_bValue;
}

void Keybind::KeybindUpdate(int key, bool keyDown) {
	if (IsRebinding) {
		m_iKey = key;

		IsRebinding = false;
		return;
	}

	if (m_iKey != key)
		return; // Skip the state checks as its not for this key

	switch (KeyState)
	{
		case Keybind::KS_Hold: {
			m_bValue = keyDown;
			if (OnStateChangeFunc)
				OnStateChangeFunc(m_bValue);

			break;
		}
		case Keybind::KS_Toggle: {
			if (m_bpLinkTarget != nullptr)
				m_bValue = *m_bpLinkTarget; // Get the current value of the target link

			if (keyDown) {
				m_bValue = !m_bValue;
				if (OnStateChangeFunc)
					OnStateChangeFunc(m_bValue);
			}

			break;
		}
		case Keybind::KS_Always:
		default:
			break;
	}

	if (m_bpLinkTarget != nullptr)
		*m_bpLinkTarget = m_bValue;
}

BYTE* Keybind::SerializeKeybind() {
	return nullptr;
}

#pragma endregion