#include "../../Source.hpp"

#pragma region Variables

static BigStep* myInst = nullptr;
static bool m_bStatusChanged = false;

static ReferenceHub* myHub = nullptr;
static CharacterController* myChar = nullptr;

static bool m_bWasEnabled = false;
static float m_fOldOffset = 0.f;
static float m_fOldHeight = 0.f;

#pragma endregion
#pragma region Functions

static void OnKeybindChanged(bool val) {
	if (!myHub || !myHub->IsAlive())
		return;

	if (!val && m_bWasEnabled) {
		CharacterController* c = myHub->GetFPM()->GetCharController();
		c->SetHeight(m_fOldHeight);
		c->SetStepOffset(m_fOldOffset);

		m_bStatusChanged = true;
		return;
	}

	if (!myInst->IsActive || !myInst->keybind->IsKeybindActive())
		return;

	CharacterController* c = myHub->GetFPM()->GetCharController();
	if (val) {
		if (m_fOldOffset == 0.f) {
			m_fOldOffset = c->GetStepOffset();
			m_fOldHeight = c->GetHeight();
		}

		c->SetHeight(m_fOldHeight * 1.1f);
		c->SetStepOffset(15.f); // 1.8f
		m_bStatusChanged = true;
		m_bWasEnabled = true;
	}
}

#pragma endregion

const wchar_t* BigStep::Status(bool* has) {
	*has = true;
	if (!keybind)
		return L"Inactive";

	return keybind->IsKeybindActive() ? L"Active" : L"Inactive";
}
bool BigStep::StatusUpdated() {
	return m_bStatusChanged;
}

void BigStep::Start() {
	myInst = this;

	keybind = Keybind::CreateKeybind("Step", Keybind::Keys::B, Keybind::KS_Hold);
	keybind->OnStateChangeFunc = OnKeybindChanged;

	Config::AddEntry<bool>(hashWideString(L"Step_active"), &IsActive);
	Config::AddKeybindEntry(hashWideString(L"Step_key"), keybind);
}

void BigStep::OnConnect() {
	myHub = ReferenceHub::GetLocalHub();
}
void BigStep::OnDisconnect() {
	myHub = nullptr;
}

void BigStep::OnEnable() {
	OnKeybindChanged(true);
}
void BigStep::OnDisable() {
	OnKeybindChanged(false);
}