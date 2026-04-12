#pragma once
#include "InputCommand.h"
class InputEnterCommand: public InputCommand
{	
	void Execute() const override;
	void Execute(const AppContext& context) const override;
};

