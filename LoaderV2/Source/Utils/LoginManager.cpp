#include "../Source.hpp"

#include <fstream>
#include <filesystem>

#pragma region Types & Definitions

struct LoginThreadData {
	char* username;
	size_t usernameLen;
	char* token;
	size_t tokenLen;
};

#pragma endregion
#pragma region Variables

bool LoginManager::IsLoggedIn = false;
bool LoginManager::VerifingLogin = false;
bool LoginManager::LoggingIn = false;

bool LoginManager::RememberMe = false;

#pragma endregion
#pragma region Functions

static void VerifyLogin(LoginThreadData* data) {
	LoginManager::VerifingLogin = true;

	//Sleep(5000);

	LoginManager::IsLoggedIn = true; // false
	LoginManager::VerifingLogin = false;
}
static void LoginThreadFn(LoginThreadData* data) {
	LoginManager::LoggingIn = true;

	//TODO
	Sleep(1250);

	LoginManager::LoggingIn = false;

	// Delete the data as we wont use it anymore
	delete data;
}

#pragma endregion

void LoginManager::Init() {
	// Pull the file "zjuser.dat" from current directory
	// If the file doesn't exist skip the next part
	// Execute VerifyLogin on another thread so we dont block the window creation

	CreateThread(0, 0, (LPTHREAD_START_ROUTINE)VerifyLogin, nullptr, 0, 0);
}
void LoginManager::Login(char* name, char* token) {
	size_t nlen = strnlen_s(name, 32);
	if (nlen < 3) {
		MessageBoxA(0, "Username is too short.", "Loader", MB_ICONERROR | MB_OK);
		return;
	}
	if (nlen > 32) {
		MessageBoxA(0, "Username is too long.", "Loader", MB_ICONERROR | MB_OK);
		return;
	}

	size_t tlen = strnlen_s(token, 64);
	if (tlen != 36) {
		MessageBoxA(0, "Token is not a valid guid.", "Loader", MB_ICONERROR | MB_OK);
		return;
	}

	LoginThreadData* data = new LoginThreadData();
	data->username = name;
	data->usernameLen = nlen;
	data->token = token;
	data->tokenLen = tlen;

	CreateThread(0, 0, (LPTHREAD_START_ROUTINE)LoginThreadFn, data, 0, 0);
}