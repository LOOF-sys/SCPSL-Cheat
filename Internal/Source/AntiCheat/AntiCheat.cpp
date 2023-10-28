#include "..\Source.hpp"
#include "..\Functions\Functions.hpp"

bool Detected = false;
bool HandlingCall = false;
void Callback(CONTEXT* Context) // crashes cause not handled right
{
	if (HandlingCall)
	{
		RtlRestoreContext(Context, nullptr);
		HandlingCall = false;
	}
	HandlingCall = true;
	if ((*(PBYTE)Context->Rip) == 0x0F)
	{
		Detected = true;
	}
	HandlingCall = false;
	RtlRestoreContext(Context, nullptr);
}

namespace AntiCheat
{
	void ActivateHwidSpoofer()
	{
		return;
		Functions::SetInstrumentationCallback(Callback);
	}
}