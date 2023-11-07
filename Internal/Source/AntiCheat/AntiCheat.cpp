#include "..\Source.hpp"
#include "..\Functions\Functions.hpp"

bool Detected = false;
bool HandlingCall = false;
void Callback(CONTEXT* Context)
{
	return;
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

uint64_t Calls = 0;
void CountCallback(PCONTEXT Context)
{
	InterlockedAdd64((volatile LONG64*)&Calls, 1);
}

namespace AntiCheat // instrumental callbacks are detected
{
	void ActivateHwidSpoofer()
	{
		return;
		Functions::SetInstrumentationCallback(Callback); // detected
	}

	void ActivateCallbackTest()
	{
		Functions::SetInstrumentationCallback(CountCallback);
	}

	uint64_t GetCalls()
	{
		return Calls;
	}
}