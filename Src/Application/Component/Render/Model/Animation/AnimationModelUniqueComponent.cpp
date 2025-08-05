#include "AnimationModelUniqueComponent.h"

#include "../../../Transform/3D/Transform3DUniqueComponent.h"
#include "../../Shader/ShaderTypeUniqueComponent.h"

#include "../../../../GameObject/GameObject.h"

#include "../../../../Utility/Json/JsonUtility.h"
#include "../../../../Utility/ImGui/ImGuiUtility.h"
#include "../../../../Utility/BitShift/BitShiftUtility.h"

void AnimationModelUniqueComponent::Init()
{
	m_modelWork = nullptr;

	if (!m_modelWork)
	{
		m_modelWork = std::make_shared<KdModelWork>();
	}

	m_assetFilePathMultipleComponent.Init();
}
void AnimationModelUniqueComponent::PostLoadInit()
{  
	// 所有者のポインタをセット
	if (auto owner_ = GetOwner())
	{
		m_transform3DUniqueComponent = owner_->GetComponent<Transform3DUniqueComponent>();
		m_shaderTypeUniqueComponent  = owner_->GetComponent<ShaderTypeUniqueComponent> ();
	}
}

void AnimationModelUniqueComponent::Draw(const CommonEnum::ShaderBaseType Type)
{
	auto transform3DUniqueComponent_ = m_transform3DUniqueComponent.lock();
	auto shaderTypeUniqueComponent_  = m_shaderTypeUniqueComponent.lock ();

	if (!transform3DUniqueComponent_                             ) { return; }
	if (!shaderTypeUniqueComponent_                               ) { return; }
	if (!shaderTypeUniqueComponent_->CanDrawByShaderBaseType(Type)) { return; }
	if (!m_modelWork                                              ) { return; }

	KdShaderManager::Instance().m_StandardShader.DrawModel(*m_modelWork, transform3DUniqueComponent_->GetMatrix(), shaderTypeUniqueComponent_->GetColor());
}

void AnimationModelUniqueComponent::DeserializePrefabData(const nlohmann::json& Json)
{
	if (Json.is_null()) { return; }

	if (Json.contains("AssetFilePathCommonLogicComponent")) { m_assetFilePathMultipleComponent.DeserializePrefabData(Json["AssetFilePathCommonLogicComponent"]); }

	// "Json"が読み込まれた際にアセットのファイルパスが設定されていれば実行
	if (m_modelWork && !m_assetFilePathMultipleComponent.GetAssetFilePath().empty())
	{
		m_modelWork->SetModelData(m_assetFilePathMultipleComponent.GetAssetFilePath());
	}
}
nlohmann::json AnimationModelUniqueComponent::SerializePrefabData()
{
	auto json_ = nlohmann::json();

	json_["AssetFilePathCommonLogicComponent"] = m_assetFilePathMultipleComponent.SerializePrefabData();

	return json_;
}

void AnimationModelUniqueComponent::ImGuiPrefabDataInspector()
{
	m_assetFilePathMultipleComponent.ImGuiPrefabDataInspector();

	if (m_assetFilePathMultipleComponent.GetHasPathChanged())
	{
		if (!m_modelWork)
		{
			m_modelWork = std::make_shared<KdModelWork>();
		}

		m_modelWork->SetModelData(m_assetFilePathMultipleComponent.GetAssetFilePath());
	}
}