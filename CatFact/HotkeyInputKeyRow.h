#pragma once
#include "HotkeyPanelDynamicRow.h"

enum InputKeyState {
    SET,
    UNSET,
    LISTENING,
};

class HotkeyInputKeyRow :
    public HotkeyPanelDynamicRow
{
    InputKeyState currentState_;
    int keyValue_;    
public:
    HotkeyInputKeyRow(wxPanel* panel, int defaultValue);
    void CreateRowUI() override;
    void UpdateUI() override;
    void GetRowAction() override;
};

