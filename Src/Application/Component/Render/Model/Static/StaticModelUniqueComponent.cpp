#include "StaticModelUniqueComponent.h"

#include "../../../Transform/3D/Transform3DUniqueComponent.h"
#include "../../Shader/ShaderTypeUniqueComponent.h"

#include "../../../../GameObject/GameObject.h"

#include "../../../../Utility/Json/JsonUtility.h"
#include "../../../../Utility/ImGui/ImGuiUtility.h"
#include "../../../../Utility/Common/CommonConstant.h"
#include "../../../../Utility/BitShift/BitShiftUtility.h"

void StaticModelUniqueComponent::Init()
{
	m_modelData = nullptr;

	if (!m_modelData)
	{
		m_modelData = std::make_shared<KdModelData>();
	}
	
	m_assetFilePathMultipleComponent.Init();
}
void StaticModelUniqueComponent::PostLoadInit()
{
	// 所有者のポインタをセット
	if (auto owner_ = GetOwner())
	{
		m_transform3DUniqueComponent = owner_->GetComponent<Transform3DUniqueComponent>();
		m_shaderTypeUniqueComponent  = owner_->GetComponent<ShaderTypeUniqueComponent>();
	}
}

void StaticModelUniqueComponent::Draw(const CommonEnum::ShaderBaseType Type)
{
	auto transform3DUniqueComponent_ = m_transform3DUniqueComponent.lock();
	auto shaderTypeCommonComponent_ = m_shaderTypeUniqueComponent.lock();

	if (!transform3DUniqueComponent_                              ) { return; }
	if (!shaderTypeCommonComponent_                               ) { return; }
	if (!shaderTypeCommonComponent_->CanDrawByShaderBaseType(Type)) { return; }
	if (!m_modelData                                              ) { return; }
	
	KdShaderManager::Instance().m_StandardShader.DrawModel(*m_modelData, transform3DUniqueComponent_->GetMatrix(), shaderTypeCommonComponent_->GetColor());
}

void StaticModelUniqueComponent::DeserializePrefabData(const nlohmann::json& Json)
{
	if (Json.is_null()) { return; }

	if (Json.contains("AssetFilePathCommonLogicComponent")) { m_assetFilePathMultipleComponent.DeserializePrefabData(Json["AssetFilePathCommonLogicComponent"]); }


	// "Json"が読み込まれた際にアセットのファイルパスが設定されていれば実行
	if (m_modelData && !m_assetFilePathMultipleComponent.GetAssetFilePath().empty())
	{
		m_modelData = KdAssets::Instance().m_modeldatas.GetData(m_assetFilePathMultipleComponent.GetAssetFilePath());
	}
}
nlohmann::json StaticModelUniqueComponent::SerializePrefabData()
{
	auto json_ = nlohmann::json();

	json_["AssetFilePathCommonLogicComponent"] = m_assetFilePathMultipleComponent.SerializePrefabData();

	return json_;
}

void StaticModelUniqueComponent::ImGuiPrefabDataInspector()
{
	m_assetFilePathMultipleComponent.ImGuiPrefabDataInspector();

	// パスが変更されたら変更を適用
	if (m_assetFilePathMultipleComponent.GetHasPathChanged())
	{
		// フライトウェイトからモデルデータを取得
		m_modelData = KdAssets::Instance().m_modeldatas.GetData(m_assetFilePathMultipleComponent.GetAssetFilePath());
	}
}