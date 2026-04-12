#pragma once
#include "FactManager.h"
#include "HotkeyManager.h"
#include "InputSender.h"
#include "ConfigManager.h"

struct AppContext
{
	FactManager& factManager;
	HotkeyManager& hotkeyManager;
	InputSender& inputSender;
	ConfigManager& configManager;
};