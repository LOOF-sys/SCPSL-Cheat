#pragma once
#include <Windows.h>
#include <iostream>
#include <Psapi.h>
#include <thread>

#include <sstream>
#include <istream>
#include <ostream>

#include <wincrypt.h>

#include "minhook/MinHook.h"
#include "ntdll.h"
#include "Functions/Functions.hpp"
#include "Logger.hpp"

#include "Hooks/Crypto.hpp"
#include "Hooks/Kernel32.hpp"