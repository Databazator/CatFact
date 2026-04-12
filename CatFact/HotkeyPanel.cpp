#include "HotkeyPanel.h"
#include "MainFrame.h"
#include "HotkeyPanelDynamicRow.h"
#include "HotkeyTitleRow.h"
#include "HotkeyInputFactRow.h"
#include "HotkeyInputKeyRow.h"

HotkeyPanel::HotkeyPanel(wxWindow* parent, MainFrame* mainFrame, AppContext& context, int topPadding, int modifiers, int vkey, bool typeIG): wxPanel(parent),
mainFrame_(mainFrame), context_(context), panelTopPadding_(topPadding), hotkeyModifiers_(modifiers), hotkeyVkey_(vkey), panelContentSizer_(nullptr), id_(-1), typeIG_(typeIG)
{	
	clearModsCmd_ = std::make_unique<ClearModifiersInputCommand>();
}

HotkeyPanel::~HotkeyPanel()
{
	UnregisterHotkey(id_);	
}

void HotkeyPanel::SetFactSetNames(std::vector<std::string>& sets)
{
	setNames_.clear();
	setNames_.assign(sets.begin(), sets.end());

	//update rows
	HotkeyData data = { setNames_ };
	for (auto& row : dynamicRows_)
	{
		row->UpdateRow(data);
	}
}

void HotkeyPanel::CreatePanelUI()
{	
	panelContentSizer_ = new wxBoxSizer(wxVERTICAL);

	panelContentSizer_->AddSpacer(panelTopPadding_);

	// temp ui creation by type
	if (typeIG_)
	{
		std::shared_ptr<HotkeyTitleRow> titleRow = std::make_shared<HotkeyTitleRow>(this, *this, "In-Game");
		std::shared_ptr<HotkeyInputKeyRow> chatRow = std::make_shared<HotkeyInputKeyRow>(this, WXK_RETURN);
		std::shared_ptr<HotkeyInputFactRow> factRow = std::make_shared<HotkeyInputFactRow>(this, setNames_);
		std::shared_ptr<HotkeyInputKeyRow> sendRow = std::make_shared<HotkeyInputKeyRow>(this, WXK_RETURN);

		titleRow->CreateRowUI();
		chatRow->CreateRowUI();
		factRow->CreateRowUI();
		sendRow->CreateRowUI();

		panelContentSizer_->Add(titleRow->GetPanel());
		panelContentSizer_->Add(chatRow->GetPanel());
		panelContentSizer_->Add(factRow->GetPanel());
		panelContentSizer_->Add(sendRow->GetPanel());

		this->SetSizer(panelContentSizer_);
		panelContentSizer_->SetSizeHints(m_parent);

		dynamicRows_.push_back(titleRow);
		dynamicRows_.push_back(chatRow);
		dynamicRows_.push_back(factRow);
		dynamicRows_.push_back(sendRow);
	}
	else
	{
		std::shared_ptr<HotkeyTitleRow> titleRow = std::make_shared<HotkeyTitleRow>(this, *this, "General");		
		std::shared_ptr<HotkeyInputFactRow> factRow = std::make_shared<HotkeyInputFactRow>(this, setNames_);		

		titleRow->CreateRowUI();		
		factRow->CreateRowUI();		

		panelContentSizer_->Add(titleRow->GetPanel());		
		panelContentSizer_->Add(factRow->GetPanel());		

		this->SetSizer(panelContentSizer_);
		panelContentSizer_->SetSizeHints(m_parent);

		dynamicRows_.push_back(titleRow);		
		dynamicRows_.push_back(factRow);
	}
}

wxPanel* HotkeyPanel::GetPanel()
{
	return this;
}

int HotkeyPanel::GetHotkeyId()
{
	return id_;
}

void HotkeyPanel::HandleHotkeyActivation()
{
	clearModsCmd_->Execute(context_);

	for (auto& row : dynamicRows_)
	{
		row->GetRowAction()->Execute(context_);
	}
}

int HotkeyPanel::GetHotkeyModifiers()
{
	return hotkeyModifiers_;
}

int HotkeyPanel::GetHotkeyVirtualKey()
{
	return hotkeyVkey_;
}

void HotkeyPanel::Register()
{
	if (id_ < 0)
	{
		id_ = context_.hotkeyManager.GetNewId();
	}

	if (!RegisterHotkey(id_))
	{
		id_ = -1;
	}
}

void HotkeyPanel::Unregister()
{
	if (!UnregisterHotkey(id_))
		id_ = -1;
}

void HotkeyPanel::UpdatePanelUI()
{
}

bool HotkeyPanel::RegisterHotkey(int id)
{
	if (id < 0) return false;
	return mainFrame_->RegisterHotKey(id, hotkeyModifiers_, hotkeyVkey_);
}

bool HotkeyPanel::UnregisterHotkey(int id)
{
	if (id < 0) return false;
	return mainFrame_->UnregisterHotKey(id);
}
