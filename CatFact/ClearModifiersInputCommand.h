#pragma once
#include "InputCommand.h"
class ClearModifiersInputCommand :
    public InputCommand
{
    void Execute() const override;
    void Execute(const AppContext& context) const override;
};

