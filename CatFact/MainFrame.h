#pragma once
#include <wx/wx.h>
#include "HotkeyManager.h"
#include "ConfigManager.h"
#include "FactManager.h"
#include "InputSender.h"
#include "HotkeyPanel.h"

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

	int temp = 1;
	wxPanel* mainPanel_;

	std::vector<std::unique_ptr<HotkeyPanel>> hotkeyPanels_;

	wxBoxSizer* mainSizer_;
	wxPanel* hotkeysPanel_;
	wxBoxSizer* hotkeysSizer_;
	wxPanel* hotkeysPanel2_;
	wxBoxSizer* hotkeysSizer2_;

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
	void CreateHotkeyPanel(wxPanel* panel, wxBoxSizer* sizer);
	void CreateStaticHotkeyInfopanel(wxPanel* panel, const wxSize& size, const int vertOffset);
	void OnToggleCatFactButtonClicked(wxCommandEvent& event);
	void OnTestButtonClicked(wxCommandEvent& event);
	void OnTestTextFieldChanged(wxCommandEvent& event);
	void CreateHotkeyPanels();

	void OnHotkeyActivated(wxKeyEvent& event);
};