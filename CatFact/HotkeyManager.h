#pragma once

#include <unordered_map>
#include <functional>
#include <wx/wx.h>
#define WIN32_LEAN_AND_MEAN
#include <windows.h>


class HotkeyManager
{
	int nextHotkeyId_ = 1;	
public:
	HotkeyManager();
	int GetNewId();
	
	/*void HandleHotkeyEvent(int eventId);
	int Register(wxFrame* frame, int modifiers, int vk, std::function<void()> callback);
	void Unregister(wxFrame* frame, int hotkeyId);
	void UnregisterAllHotkeys(wxFrame* frame);*/
};


