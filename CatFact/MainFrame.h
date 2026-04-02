#pragma once
#include <wx/wx.h>
#include "HotkeyManager.h"
#include "ConfigManager.h"
#include "FactManager.h"
#include "InputSender.h"

struct AppContext
{
	FactManager& factManager;
	HotkeyManager& hotkeyManager;
	InputSender& inputSender;
	ConfigManager& configManager;
};

class MainFrame : public wxFrame
{
	bool isCatFactActive_ = false;
	AppContext context_;
	const wxSize& windowSize_;

	wxButton* toggleCatFactButton_;
	wxButton* testButton_;
	wxTextCtrl* testTextCtrl_;
public:
	MainFrame(const wxString& title, const wxSize& windowSize, const AppContext& context);
	~MainFrame();
private:
	void CreateUI();
	void CreateTestUI(wxPanel* panel, const wxSize& size);
	void CreateMenu();
	void CreateHotkeyInfopanel(wxPanel* panel, const wxSize& size, const int vertOffset);
	void OnToggleCatFactButtonClicked(wxCommandEvent& event);
	void OnTestButtonClicked(wxCommandEvent& event);
	void OnTestTextFieldChanged(wxCommandEvent& event);

	void OnHotkeyActivated(wxKeyEvent& event);
};