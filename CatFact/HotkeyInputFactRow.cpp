#include "HotkeyInputFactRow.h"
#include "InputFactCommand.h"

HotkeyInputFactRow::HotkeyInputFactRow(wxPanel* panel, std::vector<std::string>& setNames): HotkeyPanelDynamicRow(panel), setNames_(setNames)
{
}

void HotkeyInputFactRow::CreateRowUI()
{
	CreateRowPanel();

	wxStaticText* prefixText = new wxStaticText(this, wxID_ANY, "- input ");
	wxStaticText* factText = new wxStaticText(this, wxID_ANY, "Fact");
	factText->SetForegroundColour(*wxBLUE);

	wxStaticText* lBracket = new wxStaticText(this, wxID_ANY, "(");
	wxStaticText* rBracket = new wxStaticText(this, wxID_ANY, ")");
	wxFont font = lBracket->GetFont();
	font.SetStyle(wxFONTSTYLE_ITALIC);
	lBracket->SetFont(font);
	rBracket->SetFont(font);
	
    wxArrayString choices;
    for (const auto& name : setNames_)
    {
        choices.Add(name);
    }
    setChoice_ = new wxChoice(this, wxID_ANY, wxDefaultPosition, wxSize(100,16), choices, wxALIGN_CENTER);
	wxFont choiceFont(7, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL);
	setChoice_->SetFont(choiceFont);
	setChoice_->SetSelection(0);
	std::string setName = (setChoice_->GetStringSelection()).ToStdString();


	rowSizer_->AddSpacer(5);
	rowSizer_->Add(prefixText);
	rowSizer_->Add(factText);

	rowSizer_->Add(lBracket);
	rowSizer_->Add(setChoice_, wxALIGN_CENTER_VERTICAL);
	rowSizer_->Add(rBracket);

	this->SetSizer(rowSizer_);
	rowSizer_->SetSizeHints(this);
}

void HotkeyInputFactRow::UpdateUI()
{
}

void HotkeyInputFactRow::UpdateRow(HotkeyData data)
{
	if (setChoice_ != nullptr)
	{
		//setChoice_->Clear();
		setChoice_->Set(data.setNames_);
		setChoice_->SetSelection(0);
	}
}

std::shared_ptr<InputCommand> HotkeyInputFactRow::GetRowAction()
{
	std::string setName = setChoice_->GetStringSelection().ToStdString();
	return std::make_shared<InputFactCommand>(setName);
}
