#pragma once
#include <wx/wx.h>
class HotkeyPanelDynamicRow
{
protected:
	wxPanel* parentPanel_;
	wxPanel* rowPanel_;
	wxBoxSizer* rowSizer_;
public:
	HotkeyPanelDynamicRow(wxPanel* parentPanel);
	virtual void CreateRowUI();
    virtual void UpdateUI();
	virtual wxPanel* GetPanel();
	virtual void GetRowAction();
protected:
	virtual void CreateRowPanel();
};

