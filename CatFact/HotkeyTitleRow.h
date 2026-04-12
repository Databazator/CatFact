#pragma once
#include "HotkeyPanelDynamicRow.h"
#include "HotkeyPanel.h"
class HotkeyTitleRow :
    public HotkeyPanelDynamicRow
{
    std::string tag_;
    HotkeyPanel& hotkeyPanel_;
public:
    HotkeyTitleRow(wxPanel* parent, HotkeyPanel& hotkey, std::string tag = "");
    void CreateRowUI() override;
    void UpdateUI() override;
    std::shared_ptr<InputCommand> GetRowAction() override;
};

