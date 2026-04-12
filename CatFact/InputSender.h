#pragma once
#include <string>
#include <windows.h>
#include <winuser.h>

enum class KeyType {
	VirtualKey,
	Unicode
};

struct Key {
	KeyType type;
	WORD value;
};

class InputSender
{
public:
	InputSender();
	void SendStringInput(const std::string& input, int sleepDurationMs = 5);
	void SendEnter(int sleepDurationMs = 50);
	void SendUnicode(const WORD& key, int sleepDurationMs = 50);
	void ReleaseModifiers();
private:
	void SendKey(const Key& key, bool keyUp);
	void PrepareKeyInput(const Key& key, bool keyUp, INPUT& input);	
	static std::wstring StringToWString(const std::string& str);
};