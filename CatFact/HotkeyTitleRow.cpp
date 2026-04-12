#include "HotkeyTitleRow.h"
#include "EmptyInputCommand.h"

HotkeyTitleRow::HotkeyTitleRow(wxPanel* parent, HotkeyPanel& hotkey, std::string tag): HotkeyPanelDynamicRow(parent), hotkeyPanel_(hotkey), tag_(tag)
{
}

void HotkeyTitleRow::CreateRowUI() {
	CreateRowPanel();

	wxStaticText* titleText = new wxStaticText(this, wxID_ANY, "HOTKEY: ");
	wxFont titleFont = titleText->GetFont();
	titleFont.SetWeight(wxFONTWEIGHT_BOLD);
	titleText->SetFont(titleFont);
	

	std::string hotkeyString = "Alt + " + std::string(1, static_cast<char>(hotkeyPanel_.GetHotkeyVirtualKey()));
	wxStaticText* hotkeyText = new wxStaticText(this, wxID_ANY, hotkeyString);
	wxFont hotkeyFont = hotkeyText->GetFont();
	hotkeyFont.SetStyle(wxFONTSTYLE_ITALIC);
	hotkeyText->SetFont(hotkeyFont);
	hotkeyText->SetForegroundColour(*wxBLUE);

	
	rowSizer_->Add(titleText);

	if (!tag_.empty())
	{
		std::string tag = "(" + tag_ + ") ";
		wxStaticText* tagText = new wxStaticText(this, wxID_ANY, tag);
		rowSizer_->Add(tagText);
	}

	rowSizer_->Add(hotkeyText);

	this->SetSizer(rowSizer_);
	rowSizer_->SetSizeHints(this);
}

void HotkeyTitleRow::UpdateUI()
{

}

std::shared_ptr<InputCommand> HotkeyTitleRow::GetRowAction()
{
	return std::make_shared<EmptyInputCommand>();
}


