#include "../../Source.hpp"

static uint32_t vcKey = 0;
static ReferenceHub* myReferenceHub = nullptr;
static ETeam myTeam = ETeam_Dead;

bool VoiceToggle::OnKey(uint32_t k) {
	if (disableInSpect && myTeam == ETeam_Dead)
		goto Orig;
	if (vcKey == k && IsActive && secondCheck)
		return true;

	Orig:
	return false;
}
bool VoiceToggle::OnKeyDown(uint32_t k) {
	if (disableInSpect && myTeam == ETeam_Dead)
		goto Orig;
	if (vcKey == k && IsActive && secondCheck)
		return true;

	Orig:
	return false;
}

static bool m_lastValue = false;
bool VoiceToggle::StatusUpdated() {
	bool curr = IsActive && secondCheck;
	if (curr != m_lastValue) {
		m_lastValue = curr;
		return true;
	}

	return false;
}

void VoiceToggle::Start() {
	UsesUnityInput = true;

	keybind = Keybind::CreateKeybind("voicetoggle", Keybind::Keys::NumNine, Keybind::KS_Toggle);
	keybind->LinkTo(&secondCheck);

	Config::AddEntry(hashWideString(L"VoiceToggle_active"), &IsActive);
	Config::AddEntry(hashWideString(L"VoiceToggle_spec"), &disableInSpect);

	//Config::AddKeybindEntry(hashWideString(L"VoiceToggle_key"), keybind);
}
void VoiceToggle::Update() {
	if (myReferenceHub && _g->IsConnected)
		myTeam = myReferenceHub->GetTeam();
	if (!IsActive || secondCheck)
		return;

	vcKey = NewInput::GetKey(ActionName_VoiceChat);
}

void VoiceToggle::OnConnect() {
	myReferenceHub = ReferenceHub::GetLocalHub();
}