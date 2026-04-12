#pragma once
#include "AppContext.h"

class InputCommand {
public:
	virtual ~InputCommand() {}
	virtual void Execute() const = 0;
	virtual void Execute(const AppContext& context) const = 0;
};