#include "HotkeyInputKeyRow.h"
#include "MainFrame.h"
#include "EmptyInputCommand.h"
#include "InputEnterCommand.h"
#include "InputKeyCommand.h"

HotkeyInputKeyRow::HotkeyInputKeyRow(wxPanel* panel, int defaultValue) : HotkeyPanelDynamicRow(panel), keyValue_(defaultValue), prefixText_(nullptr), setKeyButton_(nullptr)
{
	currentState_ = InputKeyState::SET;
}

void HotkeyInputKeyRow::CreateRowUI()
{
	CreateRowPanel();

	prefixText_ = new wxStaticText(this, wxID_ANY, "- input ");
	keyText_ = new wxStaticText(this, wxID_ANY, "Enter");
	keyText_->SetForegroundColour(*wxBLUE);
	setKeyButton_ = new wxButton(this, wxID_ANY, "x", wxDefaultPosition, wxSize(15, 15), wxWANTS_CHARS);
	setKeyButton_->Bind(wxEVT_BUTTON, &HotkeyInputKeyRow::OnSetKeyButtonClicked, this);

	UpdateUI();

	this->SetSizer(rowSizer_);
	rowSizer_->SetSizeHints(this);
}

void HotkeyInputKeyRow::UpdateUI()
{
	rowSizer_->Clear(false);

	rowSizer_->AddSpacer(5);
	rowSizer_->Add(prefixText_);

	keyText_->Hide();

	std::string charStr;

	switch (currentState_)
	{
	case InputKeyState::SET:	
		
		charStr = std::string(1, static_cast<char>(keyValue_));
		if (keyValue_ == WXK_RETURN)		
			charStr = "Enter";
		
		keyText_->SetLabel(charStr);
		keyText_->Show();
		rowSizer_->Add(keyText_);

		setKeyButton_->SetLabel("x");
		setKeyButton_->SetMinSize(wxSize(15, 15));

		rowSizer_->Add(setKeyButton_,0, wxALIGN_CENTER_VERTICAL);
		break;
	
	case InputKeyState::UNSET:
		setKeyButton_->SetLabel("Set");
		//setKeyButton_->InvalidateBestSize();
		setKeyButton_->SetMinSize(wxSize(-1, 18));
		setKeyButton_->SetMaxSize(wxSize(-1, 18));

		rowSizer_->Add(setKeyButton_, 0, wxALIGN_CENTER_VERTICAL);
		break;
	
	case InputKeyState::LISTENING:
		setKeyButton_->SetLabel("Press...");
		setKeyButton_->InvalidateBestSize();
		wxSize bestSize = setKeyButton_->GetBestSize();
		setKeyButton_->SetMinSize(bestSize);
		setKeyButton_->SetMaxSize(bestSize);

		rowSizer_->Add(setKeyButton_, 0, wxALIGN_CENTER_VERTICAL);
		break;	
	}

	rowSizer_->Layout();
	//rowSizer_->Fit(this);

	this->Layout();
	if (this->GetParent())
	{
		this->GetParent()->Layout();
	}

	this->Refresh();
	this->Update();	
}

std::shared_ptr<InputCommand> HotkeyInputKeyRow::GetRowAction()
{
	if (currentState_ != InputKeyState::SET)
	{
		return std::make_shared<EmptyInputCommand>();
	}
	else if (keyValue_ == WXK_RETURN)
	{
		return std::make_shared<InputEnterCommand>();
	}
	else
	{
		return std::make_shared<InputKeyCommand>(static_cast<WORD>(keyValue_));
	}
}

void HotkeyInputKeyRow::OnSetKeyButtonClicked(wxCommandEvent&)
{
	switch (currentState_)
	{
	case InputKeyState::SET:
		currentState_ = InputKeyState::UNSET;
		UpdateUI();
		break;
	case InputKeyState::UNSET:
		currentState_ = InputKeyState::LISTENING;
		setKeyButton_->Bind(wxEVT_KEY_DOWN, &HotkeyInputKeyRow::OnKeyboardInputEvent, this);
		UpdateUI();
		break;
	case InputKeyState::LISTENING:
		break;
	}
}

void HotkeyInputKeyRow::OnKeyboardInputEvent(wxKeyEvent& evt)
{
	int keyCode = evt.GetKeyCode();
	wxChar unicodeKey = evt.GetUnicodeKey();

	//// Debug key
	//
	//if (unicodeKey == WXK_NONE)
	//{
	//		//std::string s = std::string(1, static_cast<char>(keyCode)) + " pressed";
	//		std::string s = std::to_string(keyCode) + " pressed";
	//		wxLogStatus(s);		
	//}
	//else
	//{
	//	if (unicodeKey == WXK_RETURN)
	//	{
	//		wxLogStatus("Enter pressed");			
	//	}
	//	else
	//	{
	//		wxLogStatus("%c pressed (%d) | %d enter kc", unicodeKey, keyCode, WXK_RETURN);
	//	}
	//}

	// Set key
	if (unicodeKey != WXK_NONE && unicodeKey != WXK_TAB)
	{
		if (unicodeKey == WXK_RETURN || unicodeKey == WXK_NUMPAD_ENTER)
		{
			keyValue_ = WXK_RETURN;
		}
		else
		{
			keyValue_ = unicodeKey;
		}
		this->CallAfter([this]() { setKeyButton_->Unbind(wxEVT_KEY_DOWN, &HotkeyInputKeyRow::OnKeyboardInputEvent, this); });
		wxLogStatus("Key Set: %c", unicodeKey);
		currentState_ = InputKeyState::SET;
		UpdateUI();
	}	
}

HotkeyInputKeyRow::~HotkeyInputKeyRow() {
	if (setKeyButton_) {
		setKeyButton_->Unbind(wxEVT_BUTTON, &HotkeyInputKeyRow::OnSetKeyButtonClicked, this);		
	}
  }
