#include "HotkeyPanel.h"
#include "HotkeyPanelDynamicRow.h"
#include "HotkeyTitleRow.h"
#include "HotkeyInputFactRow.h"

HotkeyPanel::HotkeyPanel(wxWindow* parent, int topPadding, int modifiers, int vkey): panelTopPadding_(topPadding), hotkeyModifiers_(modifiers), hotkeyVkey_(vkey)
{
	parentWindow_ = parent;
	//CreatePanelUI();
}

void HotkeyPanel::SetFactSetNames(std::vector<std::string>& sets)
{
	setNames_.clear();
	setNames_.assign(sets.begin(), sets.end());
}

void HotkeyPanel::CreatePanelUI()
{
	panel_ = new wxPanel(parentWindow_, wxID_ANY);
	panelContentSizer_ = new wxBoxSizer(wxVERTICAL);

	panelContentSizer_->AddSpacer(panelTopPadding_);
	// tmp
	std::shared_ptr<HotkeyTitleRow> titleRow = std::make_shared<HotkeyTitleRow>(panel_, *this);
	std::shared_ptr<HotkeyInputFactRow> factRow = std::make_shared<HotkeyInputFactRow>(panel_, setNames_);

	titleRow->CreateRowUI();
	factRow->CreateRowUI();

	panelContentSizer_->Add(titleRow->GetPanel());
	panelContentSizer_->Add(factRow->GetPanel());
	panelContentSizer_->Add(new wxStaticText(panel_, wxID_ANY, "Hotkey line text 3"));
	panelContentSizer_->Add(new wxStaticText(panel_, wxID_ANY, "Hotkey line text 4"));

	panel_->SetSizer(panelContentSizer_);
	panelContentSizer_->SetSizeHints(parentWindow_);

	dynamicRows_.push_back(titleRow);
	dynamicRows_.push_back(factRow);
}

wxPanel* HotkeyPanel::GetPanel()
{
	return this->panel_;
}

void HotkeyPanel::GetPanelActionSequence()
{
}

int HotkeyPanel::GetHotkeyModifiers()
{
	return hotkeyModifiers_;
}

int HotkeyPanel::GetHotkeyVirtualKey()
{
	return hotkeyVkey_;
}

void HotkeyPanel::UpdatePanelUI()
{
}
