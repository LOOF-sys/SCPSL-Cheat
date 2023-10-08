#include <iostream>
#include <string>
#include <windows.h>
#include <TlHelp32.h>
#include <Psapi.h>
#include <thread>

namespace GameAssembly
{
	void TestFeature();
	void SetWalkSpeed(float WalkSpeed);
	void SetSprinting(bool State);
	void InitalizeGameAssembly(HMODULE GameAssembly);
}