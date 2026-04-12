#include "InputKeyCommand.h"

InputKeyCommand::InputKeyCommand(const WORD key): key_(key)
{
}

void InputKeyCommand::Execute() const
{
}

void InputKeyCommand::Execute(const AppContext& context) const
{
	context.inputSender.SendUnicode(key_);
}
