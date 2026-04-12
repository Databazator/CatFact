#pragma once
#include "HotkeyPanelDynamicRow.h"
#include <wx/wx.h>

class HotkeyInputFactRow: public HotkeyPanelDynamicRow
{
	std::vector<std::string> setNames_;
	wxChoice* setChoice_;

public:
	HotkeyInputFactRow(wxPanel* panel, std::vector<std::string>& setNames);	
	void CreateRowUI() override;
	void UpdateUI() override;
	void UpdateRow(HotkeyData data) override;
	std::shared_ptr<InputCommand> GetRowAction() override;
};

