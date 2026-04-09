#include "MainFrame.h"
#include <wx/wx.h>
#include <wx/richtext/richtextctrl.h>
#include <sstream>
#include <string>
#include <iostream>

const std::string DEFAULT_SET_NAME = "DefaultFacts";

MainFrame::MainFrame(const wxString& title, const wxSize& windowSize, const AppContext& context) 
	: wxFrame(nullptr, wxID_ANY, title ,wxDefaultPosition, wxDefaultSize, wxDEFAULT_FRAME_STYLE & ~(wxRESIZE_BORDER | wxMAXIMIZE_BOX)),
	windowSize_(windowSize), context_(context) {

	CreateUI();

	this->Bind(wxEVT_HOTKEY, &MainFrame::OnHotkeyActivated, this);
	
	// fixed hotkey registration -- In-game one and pure print
	context_.hotkeyManager.Register(this, MOD_ALT | MOD_NOREPEAT, 'Q', [this]() {
		wxLogStatus("Hotkey Action Triggered: Alt+Q");
		if (isCatFactActive_) {
			context_.inputSender.ReleaseModifiers();
			context_.inputSender.SendEnter();
			std::string fact = context_.factManager.GetRandomFact(DEFAULT_SET_NAME);
			context_.inputSender.SendStringInput(fact);
			context_.inputSender.SendEnter(5);
		}
		});
	
	context_.hotkeyManager.Register(this, MOD_ALT | MOD_NOREPEAT, 'F', [this]() {
		wxLogStatus("Hotkey Action Triggered: Alt+F");
		if (isCatFactActive_)
		{
			context_.inputSender.ReleaseModifiers();
			std::string fact = context_.factManager.GetRandomFact(DEFAULT_SET_NAME);
			context_.inputSender.SendStringInput(fact);
		}
		});
	wxLogStatus("Hotkeys Registered: Alt+Q & Alt+F");	
}

MainFrame::~MainFrame()
{
	context_.hotkeyManager.UnregisterAllHotkeys(this);
}

void MainFrame::CreateUI() {
	mainPanel_ = new wxPanel(this, wxID_ANY);

	int width, height;
	this->GetSize(&width, &height);
	int buttonWidth = 100;

	toggleCatFactButton_ = new wxButton(mainPanel_, wxID_ANY, "Start Fact", wxPoint(windowSize_.x / 2 - buttonWidth / 2, 30), wxSize(buttonWidth, 50));
	toggleCatFactButton_->Bind(wxEVT_BUTTON, &MainFrame::OnToggleCatFactButtonClicked, this);

	//this->CreateTestUI(mainPanel_, windowSize_);
	this->CreateStaticHotkeyInfopanel(mainPanel_, windowSize_, 100);	

	this->CreateMenu();
	CreateStatusBar();
}


void MainFrame::OnHotkeyActivated(wxKeyEvent& event)
{
	if (isCatFactActive_)
	{
		wxLogStatus("Hotkey Recieved> id: " + event.GetId());
		context_.hotkeyManager.HandleHotkeyEvent(event.GetId());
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
	std::string fact = context_.factManager.GetRandomFact(DEFAULT_SET_NAME);
	context_.inputSender.SendStringInput(fact);

	this->CreateHotkeyPanel(hotkeysPanel_, hotkeysSizer_);
	this->CreateHotkeyPanel(hotkeysPanel2_, hotkeysSizer2_);
}

void MainFrame::OnToggleCatFactButtonClicked(wxCommandEvent& event) {
	isCatFactActive_ = !isCatFactActive_;
	if (isCatFactActive_) {
		toggleCatFactButton_->SetLabel("Stop Fact");
		wxLogStatus("CatFact active");
	}
	else {
		toggleCatFactButton_->SetLabel("Start Fact");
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

	factMenu->Append(wxID_ANY, "Show Location");
	factMenu->Append(wxID_ANY, "Reload Facts");

	SetMenuBar(menuBar);
	Bind(wxEVT_MENU, [this](wxCommandEvent& event) {
		if (event.GetId() == wxID_EXIT) {
			Close();
		}
		});
}

void MainFrame::CreateHotkeyPanel(wxPanel* panel, wxBoxSizer* sizer)
{	
	sizer->Clear(true);
	for (int i = 0; i < temp; i++)
	{
		wxButton* btn = new wxButton(panel, wxID_ANY, "Btn " + std::to_string(i), wxDefaultPosition, wxSize(80, 30));
		sizer->Add(btn, 0);
	}
	temp++;
	panel->Layout();
}


void MainFrame::CreateHotkeyPanels()
{
	mainSizer_ = new wxBoxSizer(wxHORIZONTAL);
	hotkeyPanels_ = std::vector<std::unique_ptr<HotkeyPanel>>();

	hotkeyPanels_.push_back(std::make_unique<HotkeyPanel>(mainPanel_, 100, MOD_ALT | MOD_NOREPEAT, 'Q'));
	hotkeyPanels_.push_back(std::make_unique<HotkeyPanel>(mainPanel_, 100, MOD_ALT | MOD_NOREPEAT, 'F'));

	for (auto& panel : hotkeyPanels_)
	{
		panel->SetFactSetNames(context_.factManager.GetSetNames());
		panel->CreatePanelUI();
	}

	wxPanel* h1Panel = hotkeyPanels_[0]->GetPanel();
	wxPanel* h2Panel = hotkeyPanels_[1]->GetPanel();

	mainSizer_->Add(h1Panel, 1, wxEXPAND | wxALL, 5);
	mainSizer_->Add(h2Panel, 1, wxEXPAND | wxALL, 5);

	mainPanel_->SetSizer(mainSizer_);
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
