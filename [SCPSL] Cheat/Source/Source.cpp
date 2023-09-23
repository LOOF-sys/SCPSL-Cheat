#include "Injector/Injector.hpp"
#include "Source.hpp"

#define DLL_NAME "Internal.dll"
#define TARGET_PROCESS "SCPSL.exe"

char* ConvertPathToFileName(char* array, uint64_t size)
{
	uint64_t BackslashPosition = 0;

	for (uint64_t i = 0; i < size; i++)
	{
		if (array[i] == '\\')
		{
			BackslashPosition = i;
		}
	}

	uint64_t newlength = size - BackslashPosition;
	char* filename = new char[newlength + 1];
	filename[newlength] = '\0';

	for (uint64_t i = 0; i < newlength; i++)
	{
		filename[i] = array[++BackslashPosition];
	}

	return filename;
}

int main()
{
	Process SCPSL = TARGET_PROCESS;
	while (!SCPSL.IsInitalized())
	{
		SCPSL = TARGET_PROCESS;
	}

	char FilePath[MAX_PATH] = {};
	if (!GetFullPathNameA(DLL_NAME, MAX_PATH, FilePath, NULL))
	{
		std::cout << "1 " << GetLastError() << std::endl;
		system("pause");
		return 0;
	}

	OFSTRUCT BasicFileInfo = {};
	auto File = (HANDLE)OpenFile(DLL_NAME, &BasicFileInfo, OF_READ);
	if (Invalid(File))
	{
		std::cout << "2 " << GetLastError() << std::endl;
		system("pause");
		return 0;
	}

	LARGE_INTEGER FullFileSize = {};
	if (!GetFileSizeEx(File, &FullFileSize))
	{
		std::cout << "3 " << GetLastError() << std::endl;
		system("pause");
		return 0;
	}
	uint64_t FileSize = FullFileSize.LowPart + FullFileSize.HighPart + FullFileSize.QuadPart;

	auto FileData = (PBYTE)VirtualAlloc(nullptr, FileSize, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
	if (!FileData)
	{
		std::cout << "4 " << GetLastError() << std::endl;
		system("pause");
		return 0;
	}

	DWORD BytesRead = 0;
	if (!ReadFile(File, FileData, FileSize, &BytesRead, NULL))
	{
		std::cout << "5 " << GetLastError() << std::endl;
		system("pause");
		return 0;
	}

	if (!ManualMapDll(SCPSL.GetProcessHandle(), FileData, FileSize, true, true, true, true, DLL_PROCESS_ATTACH, nullptr))
	{
		std::cout << GetLastError() << std::endl;
		system("pause");
		return 0;
	}
}