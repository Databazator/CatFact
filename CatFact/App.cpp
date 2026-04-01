#include "App.h"
#include "MainFrame.h"
#include <wx/wx.h>
#include <memory>
#include "HotkeyManager.h"
#include "ConfigManager.h"
#include "FactManager.h"
#include "InputSender.h"

using namespace std;

wxIMPLEMENT_APP(App);

bool App::OnInit() {
	this->factManager_ = make_unique<FactManager>();
	this->inputSender_ = make_unique<InputSender>();
	this->hotkeyManager_ = make_unique<HotkeyManager>();
	this->configManager_ = make_unique<ConfigManager>();
	AppContext context{ *factManager_, *hotkeyManager_, *inputSender_, *configManager_ };

	MainFrame* mainFrame = new MainFrame("Cat Fact", defaultWindowSize_, context);
	if (!mainFrame) {
		wxLogError("Failed to create main window");
		return false;
	}

	mainFrame->Center();
	mainFrame->SetClientSize(defaultWindowSize_);
	mainFrame->Show();

	return true;
}
