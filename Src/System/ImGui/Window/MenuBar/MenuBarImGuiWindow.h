#pragma once
#include "../ImGuiWindowBase.h"

class MenuBarImGuiWindow : public ImGuiWindowBase
{

public:

	MenuBarImGuiWindow ()          = default;
	~MenuBarImGuiWindow() override = default;

	uint32_t GetTypeID() const override { return ImGuiWindowID::GetTypeID<MenuBarImGuiWindow>(); }

	void Update                        () override;
	void UpdateSaveAndLoadAllDataWindow() const;

};