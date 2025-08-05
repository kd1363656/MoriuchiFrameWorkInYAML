#pragma once
#include "../ImGuiWindowBase.h"

class SceneViewImGuiConfig;

class SceneViewImGuiWindow : public ImGuiWindowBase
{

public:

	SceneViewImGuiWindow ()          = default;
	~SceneViewImGuiWindow() override = default;

	uint32_t GetTypeID() const override { return ImGuiWindowID::GetTypeID<SceneViewImGuiWindow>(); }

	void Update                      () override;
	void UpdateSceneViewWindow       (std::shared_ptr<SceneViewImGuiConfig> SceneViewImGuiConfig) const;
	void UpdateSceneViewMousePosition(std::shared_ptr<SceneViewImGuiConfig> SceneViewImGuiConfig);

	void FindClickedGameObject(POINT& cursorPosition);

};