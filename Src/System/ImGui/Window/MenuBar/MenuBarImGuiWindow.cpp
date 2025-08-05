#include "MenuBarImGuiWindow.h"

#include "../../ImGuiManager.h"
#include "../../Config/PrefabRegistrationDataList/PrefabRegistrationDataListImGuiConfig.h"
#include "../Inspector/PrefabData/PrefabDataInspectorImGuiWindow.h"

#include "../../../../Application/Scene/SceneManager.h"
#include "../../../../Application/Scene/BaseScene/BaseScene.h"

#include "../../../../Application/FileSaveAndLoad/GameObject/GameObjectFileSaveAndLoad.h"
#include "../../../../Application/FileSaveAndLoad/Prefab/PrefabFileSaveAndLoad.h"

#include "../../../../Application/GameObject/GameObject.h"

#include "../../../../Application/Factory/Factory.h"

#include "../../../../Application/Utility/BitShift/BitShiftUtility.h"

void MenuBarImGuiWindow::Update()
{
	if (ImGui::Begin("MenuBar", nullptr, ImGuiWindowFlags_MenuBar))
	{
		if (ImGui::BeginMenuBar())
		{
			if (ImGui::BeginMenu("File"))
			{
				if (ImGui::MenuItem("Save File"))
				{
					UpdateSaveAndLoadAllDataWindow();
				}

				ImGui::EndMenu();
			}
			ImGui::EndMenuBar();
		}
	}
	ImGui::End();
}

void MenuBarImGuiWindow::UpdateSaveAndLoadAllDataWindow() const
{
	// TODOファイルの読み込み周りは絶対にリファクタリングが必要
	// "GameObjectFileIO"があるかどうかを調べる
	auto& imGuiManager_ = ImGuiManager::GetInstance();
	auto& sceneManager_ = SceneManager::GetInstance();
	auto  scene_        = sceneManager_.GetCurrentScene().lock();
	if (!scene_) { return; }

	// "SpawnData"と"PrefabList"データを保存
	if (auto fileSaveAndLoad_ = scene_->GetGameObjectFileSaveAndLoad().lock())
	{
		fileSaveAndLoad_->SaveFile();
	}
	if (auto fileSaveAndLoad_ = scene_->GetPrefabFileSaveAndLoad().lock())
	{
		fileSaveAndLoad_->SaveFile();
	}

	// "PrefabData"を保存
	if(auto prefabDataInspectorImGuiWindow_ = imGuiManager_.GetImGuiWindow<PrefabDataInspectorImGuiWindow>().lock())
	{
		prefabDataInspectorImGuiWindow_->SavePrefabData();
	}

	// "ImGui"を使う際の設定ファイルを保存
	for(const auto& [key_ , value_] : imGuiManager_.GetImGuiConfigList())
	{
		if (value_)
		{
			value_->SaveFile();
		}
	}

	BitShiftUtility::EnableFlag(ImGuiManager::PopUpFlg::Save, imGuiManager_.GetPopUpFlag());
}