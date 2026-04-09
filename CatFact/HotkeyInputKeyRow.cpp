#include "HotkeyInputKeyRow.h"

HotkeyInputKeyRow::HotkeyInputKeyRow(wxPanel* panel, int defaultValue): HotkeyPanelDynamicRow(panel), keyValue_(defaultValue)
{
	currentState_ = InputKeyState::SET;
}

void HotkeyInputKeyRow::CreateRowUI()
{
	CreateRowPanel();

	rowPanel_->SetSizer(rowSizer_);
	rowSizer_->SetSizeHints(rowPanel_);
}

void HotkeyInputKeyRow::UpdateUI()
{
}

void HotkeyInputKeyRow::GetRowAction()
{
}
