#pragma once
#include "../../RenderUniqueComponentBase.h"
#include "../../../AssetFilePath/AssetFilePathMultipleComponent.h"

#include "../../../../Utility/Common/CommonEnum.h"

class ShaderTypeUniqueComponent;
class Transform3DUniqueComponent;

class StaticModelUniqueComponent : public RenderUniqueComponentBase
{

public:

	StaticModelUniqueComponent ()          = default;
	~StaticModelUniqueComponent() override = default;

	uint32_t GetTypeID() const override { return ComponentID::GetTypeID<StaticModelUniqueComponent>(); }

	void Init        () override;
	void PostLoadInit() override;

	void Draw(const CommonEnum::ShaderBaseType Type) override;
	
	void           DeserializePrefabData(const nlohmann::json& Json) override;
	nlohmann::json SerializePrefabData()                           override;

	void ImGuiPrefabDataInspector() override;

	std::weak_ptr<KdModelData> GetModelData() { return m_modelData; }

private:

	std::shared_ptr<KdModelData> m_modelData = nullptr;

	std::weak_ptr<Transform3DUniqueComponent> m_transform3DUniqueComponent;
	std::weak_ptr<ShaderTypeUniqueComponent>  m_shaderTypeUniqueComponent;

	AssetFilePathMultipleComponent m_assetFilePathMultipleComponent;

};