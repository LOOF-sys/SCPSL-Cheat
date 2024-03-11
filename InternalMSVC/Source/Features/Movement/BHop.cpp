#include "../../Source.hpp"

static uint32_t jumpKey = 0;
static ReferenceHub* myReferenceHub = nullptr;

bool isJumpPressed = false;
bool BHop::OnKeyDown(uint32_t keycode) {
	if (keycode == jumpKey && IsActive)
		return Hooks::oGetKey(jumpKey, nullptr);

	return false;
}

void BHop::Update() {
	if (!IsActive)
		return;

	jumpKey = NewInput::GetKey(ActionName_Jump);
}

void BHop::OnConnect() {
	myReferenceHub = ReferenceHub::GetLocalHub();
}