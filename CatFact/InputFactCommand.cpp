#include "InputFactCommand.h"

InputFactCommand::InputFactCommand(std::string setName) : setName_(setName)
{
}

void InputFactCommand::Execute() const
{
}

void InputFactCommand::Execute(const AppContext& context) const
{
	std::string fact = context.factManager.GetRandomFact(setName_);
	context.inputSender.SendStringInput(fact);
}
