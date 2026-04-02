#pragma once
#include <wx/wx.h>
#include "MainFrame.h"
#include "HotkeyManager.h"
#include "ConfigManager.h"
#include "FactManager.h"
#include "InputSender.h"
#include <memory>

class App : public wxApp
{
	const wxSize defaultWindowSize_ = wxSize(600, 250);
public:
	bool OnInit();
private:
	std::unique_ptr<AppContext> context_;
	std::unique_ptr<FactManager> factManager_;
	std::unique_ptr<InputSender> inputSender_;
	std::unique_ptr<HotkeyManager> hotkeyManager_;
	std::unique_ptr<ConfigManager> configManager_;
};

