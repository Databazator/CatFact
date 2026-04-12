#pragma once
#include "InputCommand.h"
class InputFactCommand :
    public InputCommand
{
    std::string setName_;
public:
    InputFactCommand(std::string setName);
    void Execute() const override;
    void Execute(const AppContext& context) const override;
};

