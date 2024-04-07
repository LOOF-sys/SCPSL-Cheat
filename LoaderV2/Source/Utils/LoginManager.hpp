#pragma once

namespace LoginManager {
	// Do not set these fields outside of the LoginManager functions
	extern bool IsLoggedIn;
	extern bool VerifingLogin;
	extern bool LoggingIn;

	// Options (these fields can be set by anyone/anything)
	extern bool RememberMe;

	void Init();

	// Using tokens cause people can set passwords with 16bit chars but imgui does not support them natively
	void Login(char* name, char* token);
}