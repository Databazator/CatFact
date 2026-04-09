#pragma once
#include "HotkeyPanelDynamicRow.h"
#include "HotkeyPanel.h"
class HotkeyTitleRow :
    public HotkeyPanelDynamicRow
{
    HotkeyPanel& hotkeyPanel_;
public:
    HotkeyTitleRow(wxPanel* parent, HotkeyPanel& hotkey);
    void CreateRowUI() override;
    void UpdateUI() override;
    void GetRowAction() override;
};

