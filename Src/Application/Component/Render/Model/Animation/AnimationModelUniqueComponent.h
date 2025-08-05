#pragma once
#include "../../RenderUniqueComponentBase.h"
#include "../../../AssetFilePath/AssetFilePathMultipleComponent.h"

#include "../../../../Utility/Common/CommonEnum.h"

class ShaderTypeUniqueComponent;
class Transform3DUniqueComponent;

class AnimationModelUniqueComponent : public RenderUniqueComponentBase
{

public:

	AnimationModelUniqueComponent ()          = default;
	~AnimationModelUniqueComponent() override = default;

	uint32_t GetTypeID() const override { return ComponentID::GetTypeID<AnimationModelUniqueComponent>(); }

	void Init        () override;
	void PostLoadInit() override;

	void Draw(const CommonEnum::ShaderBaseType Type) override;
	
	void DeserializePrefabData (const nlohmann::json& Json) override;
	
	nlohmann::json SerializePrefabData () override;
	
	void ImGuiPrefabDataInspector () override;
	
	std::weak_ptr<KdModelWork> GetModelWork() { return m_modelWork; }

private:

	std::shared_ptr<KdModelWork> m_modelWork = nullptr;

	std::weak_ptr<Transform3DUniqueComponent> m_transform3DUniqueComponent;
	std::weak_ptr<ShaderTypeUniqueComponent>  m_shaderTypeUniqueComponent;

	AssetFilePathMultipleComponent m_assetFilePathMultipleComponent;
	
};