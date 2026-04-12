#pragma once
#include "HotkeyManager.h"
#include "ConfigManager.h"
#include "FactManager.h"
#include "InputSender.h"
#include "AppContext.h"

#include <vector>
#include <memory>
#include <wx/wx.h>

class HotkeyPanel;

enum MenuPanelID : int {
	FACTS_LOCATION = 3000,
	RELOAD_FACTS = 3001
};

class MainFrame : public wxFrame
{
	bool isCatFactActive_ = false;
	AppContext context_;
	const wxSize& windowSize_;

	int temp = 1;
	wxPanel* mainPanel_;

	std::vector<std::unique_ptr<HotkeyPanel>> hotkeyPanels_;

	wxGridSizer* mainSizer_;

	wxStaticText* loadStatusText_;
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
	void OnToggleCatFactButtonClicked(wxCommandEvent& event);	
	void CreateHotkeyPanels();
	void RegisterHotkeys();
	void UnregisterHotkeys();

	void ReloadFacts();
	void OpenFactsLocation();

	void SetLoadStatusText(bool loadSuccess);

	void OnHotkeyActivated(wxKeyEvent& event);

	void CreateStaticHotkeyInfopanel(wxPanel* panel, const wxSize& size, const int vertOffset);

	void OnTestButtonClicked(wxCommandEvent& event);
	void OnTestTextFieldChanged(wxCommandEvent& event);
};