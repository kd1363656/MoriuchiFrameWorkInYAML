#pragma once
#include "../../ImGuiWindowBase.h"

class SpawnDataInspectorImGuiWindow : public ImGuiWindowBase
{

public:

	SpawnDataInspectorImGuiWindow ()          = default;
	~SpawnDataInspectorImGuiWindow() override = default;

	uint32_t GetTypeID() const override { return ImGuiWindowID::GetTypeID<SpawnDataInspectorImGuiWindow>(); }

	void Init() override;

	void Update                          () override;
	void UpdateGameObjectTypeInfoSelector(std::shared_ptr<GameObject> GameObject) const;
	void UpdateComponentInspector        (std::shared_ptr<GameObject> GameObject) const;
	void UpdateAddComponentSelector      (std::shared_ptr<GameObject> GameObject);
	void UpdateAddComponentButton        (std::shared_ptr<GameObject> GameObject) const;

private:

	std::string m_selectedComponentName = "";

};