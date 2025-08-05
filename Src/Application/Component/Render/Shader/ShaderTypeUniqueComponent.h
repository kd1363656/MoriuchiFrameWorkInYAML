#pragma once
#include "../../../Utility/Common/CommonEnum.h"

class ShaderTypeUniqueComponent : public Component::UniqueComponentBase
{

public:

	ShaderTypeUniqueComponent ()          = default;
	~ShaderTypeUniqueComponent() override = default;
	
	uint32_t GetTypeID() const override { return ComponentID::GetTypeID<ShaderTypeUniqueComponent>(); }

	void Init() override;
	
	void ImGuiPrefabDataInspector() override;
	     
	void           DeserializePrefabData(const nlohmann::json& Json) override;
	nlohmann::json SerializePrefabData  ()                           override;

	const Math::Color& GetColor() const { return m_color; }

	uint32_t GetShaderBaseType  () const { return m_shaderBaseType;   }
	
	bool CanDrawByShaderBaseType(CommonEnum::ShaderBaseType ShaderBaseType) const;
	
private:

	Math::Color m_color = kWhiteColor;

	uint32_t m_shaderBaseType = 0u;
};