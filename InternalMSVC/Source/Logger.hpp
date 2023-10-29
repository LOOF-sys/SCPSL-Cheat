#pragma once
// This class needs to be rewritten cause its really bad as i have made most of the code a year back
//TODO: the message above!!!

#include <iostream>
#include <fstream>
#include <chrono>

class ConsoleUtils {
public:
	enum CONSOLE_COLORS {
		BLACK = 0,
		BLUE = 1,
		GREEN = 2,
		AQUA = 3,
		RED = 4,
		PURPLE = 5,
		ORANGE = 6,
		LIGHTGRAY = 7,
		GRAY = 8,
		LIGHTBLUE = 9,
		LIGHTGREEN = 10,
		CYAN = 11,
		LIGHTRED = 12,
		MAGENTA = 13,
		YELLOW = 14,
		WHITE = 15
	};

	static int MakeConsoleColor(CONSOLE_COLORS fore, CONSOLE_COLORS back) {
		return (int)((back << 4) | fore);
	}
};

// A logger that writes to a file and a console
class Logger {
public:
	// Gets the logger instance
	static Logger& GetInstance() {
		static Logger logger{};
		return logger;
	}

	// Creates a new console
	BOOL CreateConsole(const char* name = "Top G") {
		if (consoleCreated)
			return FALSE;

		BOOL res = AllocConsole();
		freopen("CONOUT$", "w", stdout);

		SetWindowTextA(GetConsoleWindow(), name);

		consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
		consoleCreated = true;

		return res;
	}
	// Closes the console if it exists
	void Close() {
		if (consoleCreated) {
			FreeConsole();
			consoleCreated = false;
		}
		if (file.is_open())
			file.close();
	}

	// Functions for writing to the console
	void Log(const char* msg, bool nl = true) {
		if (consoleCreated) {
			printf(msg);
			if (nl)
				printf("\n");
		}

		WriteToFile(msg, nl);
	}
	void Info(const char* msg, bool nl = true) {
		if (consoleCreated) {
			SetConsoleTextAttribute(consoleHandle, ConsoleUtils::MakeConsoleColor(ConsoleUtils::WHITE, ConsoleUtils::LIGHTBLUE));
			printf("[INFO]: ");
			printf(msg);

			SetConsoleTextAttribute(consoleHandle, 7);

			if (nl)
				printf("\n");
		}

		WriteToFile((std::string("[INFO]: ") + msg).c_str(), nl);
	}
	void Warn(const char* msg, bool nl = true) {
		if (consoleCreated) {
			SetConsoleTextAttribute(consoleHandle, ConsoleUtils::MakeConsoleColor(ConsoleUtils::WHITE, ConsoleUtils::ORANGE));
			printf("[WARN]:");
			SetConsoleTextAttribute(consoleHandle, ConsoleUtils::MakeConsoleColor(ConsoleUtils::LIGHTRED, ConsoleUtils::ORANGE));

			printf(" ");
			printf(msg);
			SetConsoleTextAttribute(consoleHandle, 7);

			if (nl)
				printf("\n");
		}

		WriteToFile((std::string("[WARN]: ") + msg).c_str(), nl);
	}
	void Error(const char* msg, bool nl = true) {
		if (consoleCreated) {
			SetConsoleTextAttribute(consoleHandle, ConsoleUtils::MakeConsoleColor(ConsoleUtils::WHITE, ConsoleUtils::RED));
			printf("[ERROR]:");

			SetConsoleTextAttribute(consoleHandle, ConsoleUtils::MakeConsoleColor(ConsoleUtils::YELLOW, ConsoleUtils::RED));

			printf(" ");
			printf(msg);

			SetConsoleTextAttribute(consoleHandle, 7);

			if (nl)
				printf("\n");
		}

		WriteToFile((std::string("[ERROR]: ") + msg).c_str(), nl);
	}

	void Log(const char* prefix, const char* msg, bool nl = true) {
		if (consoleCreated) {
			printf("[");
			printf(prefix);
			printf("]: ");
			printf(msg);

			if (nl)
				printf("\n");
		}

		WriteToFile((std::string("[") + prefix + "]: " + msg).c_str(), nl);
	}

	void Write(std::string str, int color = 7) {
		if (consoleCreated) {
			SetConsoleTextAttribute(consoleHandle, color);
			printf(str.c_str());

			SetConsoleTextAttribute(consoleHandle, 7); // default the console
		}

		WriteToFile(str.c_str(), false);
	}
	void WriteLine(std::string str, int color = 7) {
		if (consoleCreated) {
			SetConsoleTextAttribute(consoleHandle, color);
			printf(str.c_str());

			SetConsoleTextAttribute(consoleHandle, 7);

			printf("\n");
		}

		WriteToFile(str.c_str(), true);
	}

private:
	// The constructor
	Logger(const char* fname = "output.log") {
		using namespace std::chrono;

		file = std::ofstream(fname);
		if (file.is_open()) {
			std::time_t date = system_clock::to_time_t(system_clock::now());
			file << "--" << std::ctime(&date) << std::endl;
		}
	}

	// Writes msg to the logger file
	void WriteToFile(const char* msg, bool nl) {
		if (file.is_open()) {
			if (nl)
				file << msg << std::endl;
			else file << msg;
		}
	}

	std::ofstream file;
	bool consoleCreated = false;
	HANDLE consoleHandle = nullptr;
};

extern Logger* logger;