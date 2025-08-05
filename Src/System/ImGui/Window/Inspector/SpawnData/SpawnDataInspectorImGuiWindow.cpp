#include "SpawnDataInspectorImGuiWindow.h"
#include "../../../ImGuiManager.h"
#include "../../Hierarchy/HierarchyImGuiWindow.h"
#include "../../../Config/PrefabRegistrationDataList/PrefabRegistrationDataListImGuiConfig.h"

#include "../../../../../Application/Scene/SceneManager.h"
#include "../../../../../Application/Scene/BaseScene/BaseScene.h"

#include "../../../../../Application/Resource/ResourceController.h"
#include "../../../../../Application/Resource/Prefab/PrefabController.h"
#include "../../../../../Application/Resource/Prefab/Prefab.h"

#include "../../../../../Application/GameObject/GameObject.h"

#include "../../../../../Application/Factory/Factory.h"

void SpawnDataInspectorImGuiWindow::Init()
{
	m_selectedComponentName = "Unknown";
}
void SpawnDataInspectorImGuiWindow::Update()
{
	auto scene_ = SceneManager::GetInstance().GetCurrentScene().lock();
	if (!scene_) { return; }

	auto& imGuiManager_ = ImGuiManager::GetInstance();

	if (ImGui::Begin("SpawnDataInspector"))
	{
		if (auto hierarchy_ = imGuiManager_.GetImGuiWindow<HierarchyImGuiWindow>().lock())
		{
			if (auto gameObject_ = hierarchy_->GetInspectorWindowTargetGameObject().lock())
			{
				UpdateGameObjectTypeInfoSelector(gameObject_);
				UpdateAddComponentSelector      (gameObject_);
				UpdateAddComponentButton        (gameObject_);
				UpdateComponentInspector        (gameObject_);
			}
		}
	}
	ImGui::End();
}
void SpawnDataInspectorImGuiWindow::UpdateGameObjectTypeInfoSelector(std::shared_ptr<GameObject> GameObject) const
{
	if (!GameObject) { return; }

	auto prefabRegistrationDataListImGuiConfig_ = ImGuiManager::GetInstance().GetImGuiConfig<PrefabRegistrationDataListImGuiConfig>().lock();
	if (!prefabRegistrationDataListImGuiConfig_) { return; }

	auto scene_ = SceneManager::GetInstance().GetCurrentScene().lock();
	if (!scene_) { return; }

	auto resourceController_ = scene_->GetResourceController().lock();
	if (!resourceController_) { return; }

	auto prefabController_ = resourceController_->GetPrefabController().lock();
	if (!prefabController_) { return; }

	ImGui::Text("GameObject");

	ImGui::PushID(&prefabRegistrationDataListImGuiConfig_->GetPrefabRegistrationDataList());

	if (ImGui::BeginCombo("GameObjectTypeInfo" , "GameObjectTypeInfo"))
	{
		for (const auto& [key_ , value_] : prefabRegistrationDataListImGuiConfig_->GetPrefabRegistrationDataList())
		{
			bool isSelected_ =  GameObject->GetPrefabName() == value_.prefabName;

			if (ImGui::RadioButton(value_.prefabName.c_str(), isSelected_))
			{
				// カテゴリータイプとプレハブから"Json"ファイルを読み込む際のパラメータを渡す
				GameObject->SetPrefabName  (value_.prefabName  );
				GameObject->SetCategoryType(value_.categoryType);
			}
		}
		ImGui::EndCombo();
	}

	ImGui::PopID();
	ImGui::Separator();
}
void SpawnDataInspectorImGuiWindow::UpdateComponentInspector(std::shared_ptr<GameObject> GameObject) const
{
	if (!GameObject) { return; }

	ImGui::Separator();

	for (const auto& [key_, value_] : GameObject->GetComponentList())
	{
		ImGui::PushID(value_.get());
		
		// コンポーネント内にあるインスペクターを表示
		if (ImGui::TreeNodeEx(value_->GetTypeName().data(), ImGuiTreeNodeFlags_DefaultOpen))
		{
			ImGui::SameLine(450.0f , 0.0f);

			if (ImGui::SmallButton("Delete"))
			{
				value_->SetIsDeleteRequested(true);
			}

			value_->ImGuiSpawnDataInspector ();
			ImGui::TreePop();
		}
		
		ImGui::PopID();
	}

	ImGui::Separator();
}
void SpawnDataInspectorImGuiWindow::UpdateAddComponentSelector(std::shared_ptr<GameObject> GameObject)
{
	if (!GameObject) { return; }

	ImGui::Text("Component");

	const auto& factory_ = Factory::GetInstance();

	ImGui::PushID(&factory_.GetComponentFactoryMethodList());

	if (ImGui::BeginCombo("##ComponentType", m_selectedComponentName.c_str()))
	{
		for (const auto& [key_, value_] : factory_.GetComponentFactoryMethodList())
		{
			bool isSelected_ = m_selectedComponentName == key_;

			if (ImGui::Selectable(key_.c_str(), &isSelected_))
			{
				m_selectedComponentName = key_;
			}

			// 選択されていたら反映
			if (isSelected_)
			{
				// コンボボックスを開いたとき、キーボード操作（↑↓）で選択を開始できるように、
				// 現在選択されている項目に初期フォーカスを設定する
				ImGui::SetItemDefaultFocus();
			}

		}

		ImGui::EndCombo();
	}

	ImGui::PopID();
}
void SpawnDataInspectorImGuiWindow::UpdateAddComponentButton(std::shared_ptr<GameObject> GameObject) const
{
	if (!GameObject) { return; }

	const auto& factory_ = Factory::GetInstance();

	ImGui::SameLine(400.0f, 0.0f);

	if (ImGui::Button("Add Component"))
	{
		GameObject->AttachComponent(m_selectedComponentName);

		// コンポーネントカノンの通信を行うため"PostLoadInit"
		for (const auto& [key_ , value_] : GameObject->GetComponentList())
		{
			value_->PostLoadInit();
		}
	}
}