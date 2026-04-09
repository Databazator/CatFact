#include "HotkeyPanelDynamicRow.h"

HotkeyPanelDynamicRow::HotkeyPanelDynamicRow(wxPanel* parentPanel)
{
	parentPanel_ = parentPanel;
}

void HotkeyPanelDynamicRow::CreateRowUI()
{
}

void HotkeyPanelDynamicRow::UpdateUI()
{
}

wxPanel* HotkeyPanelDynamicRow::GetPanel()
{
	return rowPanel_;
}

void HotkeyPanelDynamicRow::GetRowAction()
{
}

void HotkeyPanelDynamicRow::CreateRowPanel()
{
	rowPanel_ = new wxPanel(parentPanel_, wxID_ANY);
	rowSizer_ = new wxBoxSizer(wxHORIZONTAL);
}
