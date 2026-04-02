#include "HotkeyManager.h"
#include <thread>
#include <string>

#define _CRT_SECURE_NO_WARNINGS
#include <wx/wx.h>

HotkeyManager::HotkeyManager()
{
	hotkeyActions_ = {};
}

void HotkeyManager::HandleHotkeyEvent(int eventId)
{
	auto it = hotkeyActions_.find(eventId);
	if (it != hotkeyActions_.end()) {
		std::thread(it->second.action).detach();
	}
}

int HotkeyManager::Register(wxFrame* frame, int modifiers, int vk, std::function<void()> callback)
{
	int id = nextHotkeyId_++;
	
	if(!frame->RegisterHotKey(id, modifiers, vk)) {	
		wxLogStatus("Hotkey registration failed: " + (char)vk);
		id--;
		return -1;
	}

	hotkeyActions_[id] = { id, modifiers, vk, callback };
	return id;
}

void HotkeyManager::Unregister(wxFrame* frame, int hotkeyId)
{
	hotkeyActions_.erase(hotkeyId);
	frame->UnregisterHotKey(hotkeyId);
}

void HotkeyManager::UnregisterAllHotkeys(wxFrame* frame)
{
	std::vector<int> keys;
	keys.reserve(hotkeyActions_.size());

	for (std::pair<int, HotkeyAction> kv : hotkeyActions_)
	{
		Unregister(frame, kv.first);
	}

	hotkeyActions_.clear();
}
