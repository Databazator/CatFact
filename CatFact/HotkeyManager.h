#pragma once

#include <unordered_map>
#include <functional>
#include <wx/wx.h>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>


struct HotkeyAction {
	int id;
	int modifiers;
	int virtualKey;
	std::function<void()> action;
};

class HotkeyManager
{
	int nextHotkeyId_ = 1;
	std::unordered_map<int, HotkeyAction> hotkeyActions_;
public:
	HotkeyManager();
	void HandleHotkeyEvent(int eventId);
	int Register(wxFrame* frame, int modifiers, int vk, std::function<void()> callback);
	void Unregister(wxFrame* frame, int hotkeyId);
	void UnregisterAllHotkeys(wxFrame* frame);
};


