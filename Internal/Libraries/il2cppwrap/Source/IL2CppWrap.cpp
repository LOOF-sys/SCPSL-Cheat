#include "Includes.hpp"

#include "../Includes/IL2CppWrap.h"

Il2CppContext* CreateIl2CppContext(Il2CppWrapOptions* options) {
	Il2CppWrapOptions* myOptions = nullptr; // Used for deleting
	if (options == nullptr) {
		// Create default options
		options = myOptions = new Il2CppWrapOptions();
	}

	// Get the unityplayer.dll
	// Using unityplayer.dll to get the GameAssembly as getting the unityplayer is not as suspicious
	HMODULE unityPlayer = options->getModuleHandle("UnityPlayer.dll");

	// This addr should point to a call that loads the GameAssembly
	uint64_t addr = Memory::ScanForPattern(unityPlayer, "48 83 EC ? 33 D2 E8 ? ? ? ? 48 89 05 ? ? ? ?");
	if (addr == 0)
		addr = Memory::ScanForPattern(unityPlayer, "E8 ? ? ? ? 48 89 05 ? ? ? ? 48 85 C0 75 05");
	
	uint64_t loadIl2CppStart = addr;

	// It does not matter in our use case that we are missing a few bytes
	uint64_t endAddr = Memory::ScanForPattern(unityPlayer, "48 C7 83 ? ? ? ? ? ? ? ? B0 01");
	if (endAddr == 0)
		endAddr = Memory::ScanForPattern(unityPlayer, "48 8D 0D ? ? ? ? E8 ? ? ? ? 48 8B 5C 24 ? B0 01 48");

	hdes hde_data; // The data of the disassembly
	hde_disasm((void*)addr, &hde_data); // Disassembles the instrution at that address

#if _DEBUG
	//std::cout << "Instruction with " << (int)hde_data.len << " bytes opcode: " << std::hex << (int)hde_data.opcode << std::endl;
#endif

	// This should pass everytime in a few loops as it if wont the sig scanner is some how broken
	while (hde_data.opcode != 0x89 /*mov*/) {
		addr += hde_data.len; // Adds the lenght of the previous instruction so we can read the instr after it
		hde_disasm((void*)addr, &hde_data); // Disassembles the instraction at the new address

#if _DEBUG
		//std::cout << "Instruction with " << (int)hde_data.len << " bytes opcode: " << std::hex << (int)hde_data.opcode << std::endl;
#endif
	}

	// Address of the GameAssembly HMODULE in the UnityPlayer's memory
	uint64_t* gIl2CppModule = (uint64_t*)(addr + hde_data.len + hde_data.disp.disp32);

#if _DEBUG 
	/*char filename[MAX_PATH];
	// Gets the name of the module (HMODULE)
	GetModuleFileNameA((HMODULE)*gIl2CppModule, filename, MAX_PATH);
	std::cout << "Found: " << filename << std::endl;*/
#endif

	// Delete the options we created
	if (myOptions != nullptr) {
		delete myOptions; // Free the created memory
		options = nullptr;
	}

	// Create the context and set the module data to it
	Il2CppContext* context = new Il2CppContext((HMODULE)*gIl2CppModule, options);
	context->SetLoadIl2CppBounds(loadIl2CppStart, endAddr); // Sets the LoadIl2Cpp bounds

	return context;
}