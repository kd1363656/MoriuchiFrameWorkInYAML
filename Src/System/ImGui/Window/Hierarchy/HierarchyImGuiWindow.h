#pragma once
#include "../ImGuiWindowBase.h"

class HierarchyImGuiWindow : public ImGuiWindowBase
{

public:

	HierarchyImGuiWindow ()          = default;
	~HierarchyImGuiWindow() override = default;

	uint32_t GetTypeID() const override { return ImGuiWindowID::GetTypeID<HierarchyImGuiWindow>(); }

	void Update                   () override;
	void UpdateAddGameObjectButton() const;

	std::weak_ptr<GameObject> GetInspectorWindowTargetGameObject() const { return m_inspectorWindowTargetGameObject; }

private:

	std::weak_ptr<GameObject> m_inspectorWindowTargetGameObject;

};