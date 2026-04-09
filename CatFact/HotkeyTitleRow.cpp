#include "HotkeyTitleRow.h"

HotkeyTitleRow::HotkeyTitleRow(wxPanel* parent, HotkeyPanel& hotkey): HotkeyPanelDynamicRow(parent), hotkeyPanel_(hotkey)
{
}

void HotkeyTitleRow::CreateRowUI() {
	CreateRowPanel();

	wxStaticText* titleText = new wxStaticText(rowPanel_, wxID_ANY, "HOTKEY: ");
	wxFont titleFont = titleText->GetFont();
	titleFont.SetWeight(wxFONTWEIGHT_BOLD);
	titleText->SetFont(titleFont);

	std::string hotkeyString = "Alt + " + std::string(1, static_cast<char>(hotkeyPanel_.GetHotkeyVirtualKey()));
	wxStaticText* hotkeyText = new wxStaticText(rowPanel_, wxID_ANY, hotkeyString);
	wxFont hotkeyFont = hotkeyText->GetFont();
	hotkeyFont.SetStyle(wxFONTSTYLE_ITALIC);
	hotkeyText->SetFont(hotkeyFont);
	hotkeyText->SetForegroundColour(*wxBLUE);

	//rowSizer_->AddSpacer(5);
	rowSizer_->Add(titleText);
	rowSizer_->Add(hotkeyText);

	rowPanel_->SetSizer(rowSizer_);
	rowSizer_->SetSizeHints(rowPanel_);
}

void HotkeyTitleRow::UpdateUI()
{

}

void HotkeyTitleRow::GetRowAction()
{
	return;
}


