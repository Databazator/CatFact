#include "InputSender.h"
#include <chrono>
#include <thread>
#include <string>
#include <vector>

InputSender::InputSender() {}

void InputSender::SendStringInput(const std::string& input, int sleepDurationMs)
{
    std::wstring winput = InputSender::StringToWString(input);
    int inputArrayLength = winput.length() * 2;
	INPUT* inputs = new INPUT[inputArrayLength]();
    
    int index = 0;
    for (wchar_t ch : winput)
    {
		INPUT keyDownInput = {};
		PrepareKeyInput({ KeyType::Unicode, ch }, false, keyDownInput);
		inputs[index++] = keyDownInput;

		INPUT keyUpInput = {};
        PrepareKeyInput({ KeyType::Unicode, ch }, true, keyUpInput);
		inputs[index++] = keyUpInput;
    }

    SendInput(inputArrayLength, inputs, sizeof(INPUT));
    std::this_thread::sleep_for(std::chrono::milliseconds(sleepDurationMs));

    delete[] inputs;
}

void InputSender::SendEnter(int sleepDurationMs)
{
	SendKey({ KeyType::VirtualKey, VK_RETURN }, false);
	SendKey({ KeyType::VirtualKey, VK_RETURN }, true);

    std::this_thread::sleep_for(std::chrono::milliseconds(sleepDurationMs));
}

void InputSender::SendUnicode(const WORD& key, int sleepDurationMs)
{
    SendKey({ KeyType::Unicode, key }, false);
    SendKey({ KeyType::Unicode, key }, true);

    std::this_thread::sleep_for(std::chrono::milliseconds(sleepDurationMs));
}

void InputSender::PrepareKeyInput(const Key& key, bool keyUp, INPUT& input)
{
    input.type = INPUT_KEYBOARD;
    if (key.type == KeyType::VirtualKey) {
        input.ki.wVk = key.value;
    } else if (key.type == KeyType::Unicode) {
        input.ki.wScan = key.value;
        input.ki.dwFlags = KEYEVENTF_UNICODE;
    }
    if (keyUp) {
        input.ki.dwFlags |= KEYEVENTF_KEYUP;
    }
}

void InputSender::SendKey(const Key& key, bool keyUp)
{
	INPUT input = {};
	PrepareKeyInput(key, keyUp, input);

	SendInput(1, &input, sizeof(INPUT));
}

void InputSender::ReleaseModifiers()
{
    INPUT inputs[3] = {};

    WORD keys[] = { VK_SHIFT, VK_CONTROL, VK_MENU };

    int idx = 0;
    for (WORD key : keys)
    {
        INPUT input = {};
        PrepareKeyInput({ KeyType::VirtualKey, key }, true, input);
		inputs[idx] = input;
        idx++;
    }

    SendInput(idx, inputs, sizeof(INPUT));
}

std::wstring InputSender::StringToWString(const std::string & str)
{
    std::wstring wstr;
    size_t size;
    wstr.resize(str.length());
    mbstowcs_s(&size, &wstr[0], wstr.size() + 1, str.c_str(), str.size());
    return wstr;
}

