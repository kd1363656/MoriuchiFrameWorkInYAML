#include "AssetFilePathMultipleComponent.h"

#include ",,/../../../Utility/ImGui/ImGuiUtility.h"

void AssetFilePathMultipleComponent::Init()
{
	m_assetFilePath.clear();
	m_hasPathChanged = false;
}

void AssetFilePathMultipleComponent::ImGuiPrefabDataInspector()
{
	// ファイルパスの変更を受け取る
	m_hasPathChanged = ImGuiUtility::SelectFolderPath("FilePath", m_assetFilePath);
}

void AssetFilePathMultipleComponent::DeserializePrefabData(const nlohmann::json& Json)
{
	if (Json.is_null()) { return; }

	m_assetFilePath = Json.value("AssetFilePath", "");
}
nlohmann::json AssetFilePathMultipleComponent::SerializePrefabData()
{
	auto json_ = nlohmann::json();

	json_["AssetFilePath"] = m_assetFilePath;

	return json_;
}