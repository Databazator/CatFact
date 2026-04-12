#pragma once
#include "InputCommand.h"
class InputKeyCommand :
    public InputCommand
{
    const WORD key_;
public:
    InputKeyCommand(const WORD key);
    void Execute() const override;
    void Execute(const AppContext& context) const override;
};

