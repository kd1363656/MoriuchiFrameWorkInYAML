#pragma once

#include"../BaseScene/BaseScene.h"

class TitleScene : public BaseScene
{

public:

	TitleScene ()          = default;
	~TitleScene() override = default;

	void Init()  override;

private:

	const std::string GAME_OBJECT_SAVE_AND_LOAD_FILE_PATH = "Asset/Data/Scene/GameScene/LoadGameObject";
	const std::string PREFAB_SAVE_AND_LOAD_LIST_FILE_PATH = "Asset/Data/Scene/GameScene/LoadPrefabList";

	const std::string_view GetGameObjectSaveAndLoadFilePath() const override { return GAME_OBJECT_SAVE_AND_LOAD_FILE_PATH; }
	const std::string_view GetPrefabSaveAndLoadListFilePath() const override { return PREFAB_SAVE_AND_LOAD_LIST_FILE_PATH; }

	void Event() override;

};
