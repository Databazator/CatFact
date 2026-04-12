#include "ClearModifiersInputCommand.h"

void ClearModifiersInputCommand::Execute() const
{
	
}

void ClearModifiersInputCommand::Execute(const AppContext& context) const
{
	context.inputSender.ReleaseModifiers();
}
