#include "InputEnterCommand.h"

void InputEnterCommand::Execute() const
{
}

void InputEnterCommand::Execute(const AppContext& context) const
{
	context.inputSender.SendEnter();
}
