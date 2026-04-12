#pragma once
#include <wx/wx.h>

#include "HotkeyPanelDynamicRow.h"
#include "AppContext.h"
#include "ClearModifiersInputCommand.h"

class MainFrame;

class HotkeyPanel: public wxPanel
{	
	bool typeIG_; // temp ingame/general type differentation
	MainFrame* mainFrame_;
	AppContext& context_;
	int id_;
	int panelTopPadding_;
	int hotkeyModifiers_;
	int hotkeyVkey_;
	std::unique_ptr<InputCommand> clearModsCmd_;

	std::vector<std::string> setNames_ = std::vector<std::string>();	

	wxBoxSizer* panelContentSizer_;
	//wxBoxSizer* panelVerticalWrapper_;

	std::vector<std::shared_ptr<HotkeyPanelDynamicRow>> dynamicRows_ = std::vector<std::shared_ptr<HotkeyPanelDynamicRow>>();

public:
	HotkeyPanel(wxWindow* parent, MainFrame* mainFrame, AppContext& context, int topPadding, int modifiers, int vkey, bool typeIG = true);
	virtual ~HotkeyPanel();
	void SetFactSetNames(std::vector<std::string>& sets);
	virtual void CreatePanelUI();
	wxPanel* GetPanel();
	int GetHotkeyId();
	void HandleHotkeyActivation();	
	int GetHotkeyModifiers();
	int GetHotkeyVirtualKey();
	void Register();
	void Unregister();
private:
	virtual void UpdatePanelUI();
	bool RegisterHotkey(int id);
	bool UnregisterHotkey(int id);
};

