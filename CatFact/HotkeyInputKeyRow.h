#pragma once
#include "HotkeyPanelDynamicRow.h"
#include <wx/wx.h>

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

    wxStaticText* prefixText_;
    wxStaticText* keyText_;
    wxButton* setKeyButton_;

public:
    HotkeyInputKeyRow(wxPanel* panel, int defaultValue); 
    ~HotkeyInputKeyRow();
    void CreateRowUI() override;
    void UpdateUI() override;
    std::shared_ptr<InputCommand> GetRowAction() override;
private:
    void OnSetKeyButtonClicked(wxCommandEvent&);  
    void OnKeyboardInputEvent(wxKeyEvent& evt);
    
};

