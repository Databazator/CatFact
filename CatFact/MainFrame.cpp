#include "MainFrame.h"
#include "HotkeyPanel.h"
#include <wx/wx.h>
#include <wx/richtext/richtextctrl.h>
#include <sstream>
#include <string>
#include <iostream>

MainFrame::MainFrame(const wxString& title, const wxSize& windowSize, const AppContext& context)
	: wxFrame(nullptr, wxID_ANY, title, wxDefaultPosition, wxDefaultSize, wxDEFAULT_FRAME_STYLE & ~(wxRESIZE_BORDER | wxMAXIMIZE_BOX)),
	windowSize_(windowSize), context_(context) {

	CreateUI();

	this->Bind(wxEVT_HOTKEY, &MainFrame::OnHotkeyActivated, this);
}

MainFrame::~MainFrame()
{
}

void MainFrame::CreateUI() {
	mainPanel_ = new wxPanel(this, wxID_ANY);

	int width, height;
	this->GetSize(&width, &height);
	int buttonWidth = 100;

	loadStatusText_ = new wxStaticText(mainPanel_, wxID_ANY, "text", wxPoint(5, 5));
	SetLoadStatusText(context_.factManager.GetLastLoadSuccess());

	toggleCatFactButton_ = new wxButton(mainPanel_, wxID_ANY, "Start Fact", wxPoint(windowSize_.x / 2 - buttonWidth / 2, 30), wxSize(buttonWidth, 50));
	toggleCatFactButton_->Bind(wxEVT_BUTTON, &MainFrame::OnToggleCatFactButtonClicked, this);

	//this->CreateTestUI(mainPanel_, windowSize_);
	//this->CreateStaticHotkeyInfopanel(mainPanel_, windowSize_, 100);	

	CreateHotkeyPanels();

	this->CreateMenu();
	CreateStatusBar();
}

void MainFrame::OnHotkeyActivated(wxKeyEvent& event)
{
	if (isCatFactActive_)
	{
		wxLogStatus("Hotkey Recieved - id: " + std::to_string(event.GetId()));

		for (auto& hotkey : hotkeyPanels_)
		{
			if (hotkey->GetHotkeyId() == event.GetId())
			{
				hotkey->HandleHotkeyActivation();
				break;
			}
		}
	}
}

void MainFrame::OnTestTextFieldChanged(wxCommandEvent& event)
{
	wxLogStatus(testTextCtrl_->GetValue());
}

void MainFrame::OnTestButtonClicked(wxCommandEvent& event) {
	wxLogStatus("Test button clicked");
	testTextCtrl_->SetFocus();
	testTextCtrl_->SetValue("");
	//std::string fact = context_.factManager.GetRandomFact();
	//context_.inputSender.SendStringInput(fact);
}

void MainFrame::OnToggleCatFactButtonClicked(wxCommandEvent& event) {
	isCatFactActive_ = !isCatFactActive_;
	if (isCatFactActive_) {
		toggleCatFactButton_->SetLabel("Stop Fact");
		RegisterHotkeys();
		wxLogStatus("CatFact active");
	}
	else {
		toggleCatFactButton_->SetLabel("Start Fact");
		UnregisterHotkeys();
		wxLogStatus("CatFact inactive");
	}
}

void MainFrame::CreateTestUI(wxPanel* panel, const wxSize& size)
{
	testButton_ = new wxButton(panel, wxID_ANY, "Test Fact", wxPoint(windowSize_.x / 2 - 100 / 2, 200), wxSize(100, -1));
	testButton_->Bind(wxEVT_BUTTON, &MainFrame::OnTestButtonClicked, this);

	testTextCtrl_ = new wxTextCtrl(panel, wxID_ANY, "", wxPoint(10, 235), wxSize(windowSize_.x - 20, -1));
	testTextCtrl_->Bind(wxEVT_TEXT, &MainFrame::OnTestTextFieldChanged, this);
}

void MainFrame::CreateMenu() {
	wxMenuBar* menuBar = new wxMenuBar;
	wxMenu* fileMenu = new wxMenu;
	wxMenu* factMenu = new wxMenu;
	menuBar->Append(fileMenu, "File");
	menuBar->Append(factMenu, "Facts");

	fileMenu->Append(wxID_ABOUT, "About");
	fileMenu->Append(wxID_EXIT, "Exit");

	factMenu->Append(MenuPanelID::FACTS_LOCATION, "Open Facts Location");
	factMenu->Append(MenuPanelID::RELOAD_FACTS, "Reload Facts");

	SetMenuBar(menuBar);
	Bind(wxEVT_MENU, [this](wxCommandEvent& event) {
		int id = event.GetId();
		switch (id)
		{
		case wxID_EXIT:
			Close();
			break;
		case MenuPanelID::RELOAD_FACTS:
			ReloadFacts();
			break;
		case MenuPanelID::FACTS_LOCATION:
			OpenFactsLocation();
			break;
		}
		});
}

void MainFrame::CreateHotkeyPanels()
{
	mainSizer_ = new wxGridSizer(1, 3, wxSize(5, 5));
	hotkeyPanels_ = std::vector<std::unique_ptr<HotkeyPanel>>();

	hotkeyPanels_.push_back(std::make_unique<HotkeyPanel>(mainPanel_, this, context_, 120, MOD_ALT | MOD_NOREPEAT, 'Q', true));
	hotkeyPanels_.push_back(std::make_unique<HotkeyPanel>(mainPanel_, this, context_, 120, MOD_ALT | MOD_NOREPEAT, 'X', true));
	hotkeyPanels_.push_back(std::make_unique<HotkeyPanel>(mainPanel_, this, context_, 120, MOD_ALT | MOD_NOREPEAT, 'F', false));
	//hotkeyPanels_.push_back(std::make_unique<HotkeyPanel>(mainPanel_, this, context_, 120, MOD_ALT | MOD_NOREPEAT, 'C', false));

	for (auto& panel : hotkeyPanels_)
	{
		panel->SetFactSetNames(context_.factManager.GetSetNames());
		panel->CreatePanelUI();

		mainSizer_->Add(panel->GetPanel(), 1, wxEXPAND | wxALL, 5);
	}

	mainPanel_->SetSizer(mainSizer_);
}

void MainFrame::RegisterHotkeys()
{
	for (auto& hotkey : hotkeyPanels_)
	{
		hotkey->Register();
	}
}

void MainFrame::UnregisterHotkeys()
{
	for (auto& hotkey : hotkeyPanels_)
	{
		hotkey->Unregister();
	}
}

void MainFrame::ReloadFacts()
{
	bool load = context_.factManager.LoadFacts();
	SetLoadStatusText(load);

	std::vector<std::string>& sets = context_.factManager.GetSetNames();

	for (auto& panel : hotkeyPanels_)
	{
		panel->SetFactSetNames(sets);
	}

	wxLogStatus("Facts Reloaded");
}

void MainFrame::OpenFactsLocation()
{
	context_.factManager.OpenFactsLocationInExplorer();
}

void MainFrame::SetLoadStatusText(bool loadSuccess)
{
	const std::string& str = context_.factManager.GetStatusMessage();
	loadStatusText_->SetLabelText(str);

	loadStatusText_->SetForegroundColour(loadSuccess ? *wxGREEN : *wxRED);
}

void MainFrame::CreateStaticHotkeyInfopanel(wxPanel* panel, const wxSize& size, const int vertOffset)
{
	wxChoice* choise = new wxChoice(panel, wxID_ANY, wxPoint(80, vertOffset), wxSize(80, 35));
	choise->Set(context_.factManager.GetSetNames());

	// explicit hotkey info before user config is done
	wxRichTextCtrl* hotkeyIGLabelText = new wxRichTextCtrl(
		panel,
		wxID_ANY,
		"",
		wxPoint(15, vertOffset),
		wxSize(200, 95),
		wxRE_READONLY | wxBORDER_NONE
	);
	// ------------------------------------------------------ 
	// Hotkey 1 Label
	hotkeyIGLabelText->BeginTextColour(*wxBLACK);
	hotkeyIGLabelText->BeginBold();
	hotkeyIGLabelText->WriteText("Hotkey 1: ");
	hotkeyIGLabelText->EndBold();
	hotkeyIGLabelText->WriteText("(In-Game): ");

	hotkeyIGLabelText->BeginTextColour(*wxBLUE);
	hotkeyIGLabelText->BeginItalic();
	hotkeyIGLabelText->WriteText("Alt + Q");
	hotkeyIGLabelText->EndItalic();
	hotkeyIGLabelText->EndTextColour();

	hotkeyIGLabelText->WriteText("\n");
	// ------------------------------------------------------
	// Hotkey 1 first line
	hotkeyIGLabelText->BeginTextColour(*wxBLACK);
	hotkeyIGLabelText->WriteText("- Inputs ");

	hotkeyIGLabelText->BeginTextColour(*wxBLUE);
	hotkeyIGLabelText->BeginItalic();
	hotkeyIGLabelText->WriteText("Enter");
	hotkeyIGLabelText->EndItalic();
	hotkeyIGLabelText->EndTextColour();

	hotkeyIGLabelText->WriteText("\n");
	// ------------------------------------------------------
	// Hotkey 1 seconds line
	hotkeyIGLabelText->BeginTextColour(*wxBLACK);
	hotkeyIGLabelText->WriteText("- Inputs ");

	hotkeyIGLabelText->BeginTextColour(*wxBLUE);
	hotkeyIGLabelText->BeginItalic();
	hotkeyIGLabelText->WriteText("Fact");
	hotkeyIGLabelText->EndItalic();
	hotkeyIGLabelText->EndTextColour();

	hotkeyIGLabelText->WriteText("\n");

	// ------------------------------------------------------
	// Hotkey 1 third line
	hotkeyIGLabelText->BeginTextColour(*wxBLACK);
	hotkeyIGLabelText->WriteText("- Inputs ");

	hotkeyIGLabelText->BeginTextColour(*wxBLUE);
	hotkeyIGLabelText->BeginItalic();
	hotkeyIGLabelText->WriteText("Enter");
	hotkeyIGLabelText->EndItalic();
	hotkeyIGLabelText->EndTextColour();



	wxRichTextCtrl* hotkeyGELabelText = new wxRichTextCtrl(
		panel,
		wxID_ANY,
		"",
		wxPoint(230, vertOffset),
		wxSize(200, 95),
		wxRE_READONLY | wxBORDER_NONE
	);
	// ------------------------------------------------------ 
	// Hotkey 1 Label
	hotkeyGELabelText->BeginTextColour(*wxBLACK);
	hotkeyGELabelText->BeginBold();
	hotkeyGELabelText->WriteText("Hotkey 2 ");
	hotkeyGELabelText->EndBold();
	hotkeyGELabelText->WriteText("(General): ");

	hotkeyGELabelText->BeginTextColour(*wxBLUE);
	hotkeyGELabelText->BeginItalic();
	hotkeyGELabelText->WriteText("Alt + F");
	hotkeyGELabelText->EndItalic();
	hotkeyGELabelText->EndTextColour();

	hotkeyGELabelText->WriteText("\n");
	// ------------------------------------------------------
	// Hotkey 1 first line
	hotkeyGELabelText->BeginTextColour(*wxBLACK);
	hotkeyGELabelText->WriteText("- Inputs ");

	hotkeyGELabelText->BeginTextColour(*wxBLUE);
	hotkeyGELabelText->BeginItalic();
	hotkeyGELabelText->WriteText("Fact");
	hotkeyGELabelText->EndItalic();
	hotkeyGELabelText->EndTextColour();

}
