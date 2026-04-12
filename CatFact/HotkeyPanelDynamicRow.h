#pragma once
#include <wx/wx.h>
#include "InputCommand.h"
#include "HotkeyData.h"
class HotkeyPanelDynamicRow: public wxPanel
{
protected:
	wxBoxSizer* rowSizer_;
public:
	HotkeyPanelDynamicRow(wxPanel* parentPanel);
	virtual ~HotkeyPanelDynamicRow();
	virtual void CreateRowUI();
    virtual void UpdateUI();
	virtual void UpdateRow(HotkeyData data);
	virtual wxPanel* GetPanel();
	virtual std::shared_ptr<InputCommand> GetRowAction() = 0;
protected:
	virtual void CreateRowPanel();
};

