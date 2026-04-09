#pragma once
#include <wx/wx.h>
#include "HotkeyPanelDynamicRow.h"

class HotkeyPanel
{
	int panelTopPadding_;
	int hotkeyModifiers_;
	int hotkeyVkey_;

	std::vector<std::string> setNames_ = std::vector<std::string>();
	
	wxWindow* parentWindow_;
	wxPanel* panel_;
	wxBoxSizer* panelContentSizer_;
	//wxBoxSizer* panelVerticalWrapper_;

	std::vector<std::shared_ptr<HotkeyPanelDynamicRow>> dynamicRows_ = std::vector<std::shared_ptr<HotkeyPanelDynamicRow>>();

public:
	HotkeyPanel(wxWindow* parent, int topPadding, int modifiers, int vkey);
	void SetFactSetNames(std::vector<std::string>& sets);
	virtual void CreatePanelUI();
	wxPanel* GetPanel();
	void GetPanelActionSequence();
	int GetHotkeyModifiers();
	int GetHotkeyVirtualKey();
private:
	virtual void UpdatePanelUI();
};

