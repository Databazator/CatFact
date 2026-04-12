#include "App.h"
#include "MainFrame.h"
#include <wx/wx.h>
#include <memory>
#include "HotkeyManager.h"
#include "ConfigManager.h"
#include "FactManager.h"
#include "InputSender.h"

#define _CRT_SECURE_NO_WARNINGS

wxIMPLEMENT_APP(App);

bool App::OnInit() {
	this->factManager_ = std::make_unique<FactManager>();
	this->inputSender_ = std::make_unique<InputSender>();
	this->hotkeyManager_ = std::make_unique<HotkeyManager>();
	this->configManager_ = std::make_unique<ConfigManager>();

	this->context_ = std::make_unique<AppContext>(*factManager_, *hotkeyManager_, *inputSender_, *configManager_);

	MainFrame* mainFrame = new MainFrame("Cat Fact", defaultWindowSize_, *context_);
	if (!mainFrame) {
		wxLogError("Failed to create main window");
		return false;
	}

	mainFrame->Center();
	mainFrame->SetClientSize(defaultWindowSize_);
	mainFrame->Show();

	return true;
}
