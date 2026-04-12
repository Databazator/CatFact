#include "HotkeyPanelDynamicRow.h"

HotkeyPanelDynamicRow::HotkeyPanelDynamicRow(wxPanel* parentPanel): wxPanel(parentPanel), rowSizer_(nullptr)
{	
}

HotkeyPanelDynamicRow::~HotkeyPanelDynamicRow()
{
}

void HotkeyPanelDynamicRow::CreateRowUI()
{
}

void HotkeyPanelDynamicRow::UpdateUI()
{
}

void HotkeyPanelDynamicRow::UpdateRow(HotkeyData data)
{

}

wxPanel* HotkeyPanelDynamicRow::GetPanel()
{
	return this;
}

void HotkeyPanelDynamicRow::CreateRowPanel()
{	
	rowSizer_ = new wxBoxSizer(wxHORIZONTAL);
}
