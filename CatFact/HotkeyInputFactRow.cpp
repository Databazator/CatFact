#include "HotkeyInputFactRow.h"

HotkeyInputFactRow::HotkeyInputFactRow(wxPanel* panel, std::vector<std::string>& setNames): HotkeyPanelDynamicRow(panel), setNames_(setNames)
{
}

void HotkeyInputFactRow::CreateRowUI()
{
	CreateRowPanel();

	wxStaticText* prefixText = new wxStaticText(rowPanel_, wxID_ANY, "- input ");
	wxStaticText* factText = new wxStaticText(rowPanel_, wxID_ANY, "Fact");
	factText->SetForegroundColour(*wxBLUE);

	wxStaticText* lBracket = new wxStaticText(rowPanel_, wxID_ANY, "(");
	wxStaticText* rBracket = new wxStaticText(rowPanel_, wxID_ANY, ")");
	wxFont font = lBracket->GetFont();
	font.SetStyle(wxFONTSTYLE_ITALIC);
	lBracket->SetFont(font);
	rBracket->SetFont(font);
	
    wxArrayString choices;
    for (const auto& name : setNames_)
    {
        choices.Add(name);
    }
    setChoice_ = new wxChoice(rowPanel_, wxID_ANY, wxDefaultPosition, wxDefaultSize, choices);
	setChoice_->SetSelection(0);

	rowSizer_->AddSpacer(5);
	rowSizer_->Add(prefixText);
	rowSizer_->Add(factText);

	rowSizer_->Add(lBracket);
	rowSizer_->Add(setChoice_);
	rowSizer_->Add(rBracket);

	rowPanel_->SetSizer(rowSizer_);
	rowSizer_->SetSizeHints(rowPanel_);
}

void HotkeyInputFactRow::UpdateUI()
{
}

void HotkeyInputFactRow::GetRowAction()
{
}
