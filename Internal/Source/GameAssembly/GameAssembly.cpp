#include "..\Source.hpp"
#include "..\Functions\Functions.hpp"
#include "il2cpp.hpp"

#if (DEBUG_MODE)
#define AlertDebugger(Text) Functions::ThrowDebugException(Text, 0);
#define AlertDebuggerInDepth(Text, ExtraInfo) Functions::ThrowDebugException(Text, ExtraInfo)
#define DisplayDebugInfo(Text) Functions::DebugInformation(Text);
#else
#define AlertDebugger(Text) 
#define AlertDebuggerInDepth(Text, ExtraInfo)
#endif

// structures
typedef struct
{
	char Unk1[0x1E8];
	PVOID Function1;
} LOCALPLAYER, * PLOCALPLAYER;

typedef struct
{
	char Unk1[8];
} FPCMOUSELOOK, * PFPCMOUSELOOK;

// function pointers (fpc = First Person Character)
using GetClassFields_t = PVOID(*)(PVOID This, uint64_t* Unk1); // parameter one is an Il2CppClass
using GetClassFieldFromName_t = PVOID(*)(PVOID This, LPCSTR Name);

GetClassFields_t GetClassFields;
GetClassFieldFromName_t GetClassFieldFromName;

namespace GameAssembly // Rt = Run Time
{
	PVOID RtGetClassFields(PVOID This, uint64_t* FieldNumber)
	{
		return GetClassFields(This, FieldNumber);
	}

	PVOID RtGetClassFieldFromName(PVOID This, LPCSTR Name)
	{
		return GetClassFieldFromName(This, Name);
	}

	void InitalizeGameAssembly(HMODULE GameAssembly)
	{
		GetClassFields = (GetClassFields_t)Functions::GetProcAddress(GameAssembly, "il2cpp_class_get_fields");
		GetClassFieldFromName = (GetClassFieldFromName_t)Functions::GetProcAddress(GameAssembly, "il2cpp_class_get_field_from_name");
		if (!GetClassFields || !GetClassFieldFromName)
		{
			std::cout << "GameAssembly Initalization Failed" << std::endl;
			AlertDebugger("GameAssembly Initalization Failed");
		}
	}
}