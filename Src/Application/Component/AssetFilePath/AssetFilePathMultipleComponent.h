#pragma once

// アセットへのファイルパスを選択するためのコンポーネント
class AssetFilePathMultipleComponent : public Component::MultipleComponentBase
{
public:

	AssetFilePathMultipleComponent()          = default;
	~AssetFilePathMultipleComponent() override = default;

	void Init() override;

	void ImGuiPrefabDataInspector() override;
	
	void           DeserializePrefabData(const nlohmann::json& Json) override;
	nlohmann::json SerializePrefabData  ()                           override;
	
	std::string_view GetAssetFilePath() const { return m_assetFilePath; }

	bool GetHasPathChanged() const { return m_hasPathChanged; }

private:

	std::string m_assetFilePath = "";

	bool m_hasPathChanged = false;
};