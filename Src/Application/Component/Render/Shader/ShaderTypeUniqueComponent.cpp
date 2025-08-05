#include "ShaderTypeUniqueComponent.h"
#include "../Model/Animation/AnimationModelUniqueComponent.h"
#include "../Model/Static/StaticModelUniqueComponent.h"

#include "../../../GameObject/GameObject.h"

#include "../../../Utility/Common/CommonEnum.h"

#include "../../../Utility/BitShift/BitShiftUtility.h"
#include "../../../Utility/Common/CommonStruct.h"
#include "../../../Utility/ImGui/ImGuiUtility.h"
#include "../../../Utility/Common/CommonEnum.h"
#include "../../../Utility/Json/JsonUtility.h"

void ShaderTypeUniqueComponent::Init()
{
	m_color = kWhiteColor;

	m_shaderBaseType = 0u;
}

void ShaderTypeUniqueComponent::ImGuiPrefabDataInspector()
{	
	ImGuiUtility::BitShiftComboSelector("ShaderBaseType" , m_shaderBaseType , ImGuiUtility::SHADER_BASE_TYPE_LIST  );
}

void ShaderTypeUniqueComponent::DeserializePrefabData(const nlohmann::json& Json)
{
	if (Json.is_null()) { return; }

	if (Json.contains("Color")) { m_color = JsonUtility::JsonToColor(Json["Color"]); }

	m_shaderBaseType = Json.value("ShaderBaseType"   , 0u);
}

nlohmann::json ShaderTypeUniqueComponent::SerializePrefabData()
{
	auto json_ = nlohmann::json();

	json_["Color"] = JsonUtility::ColorToJson(m_color);

	json_["ShaderBaseType"] = m_shaderBaseType;
	
	return json_;
}

bool ShaderTypeUniqueComponent::CanDrawByShaderBaseType(CommonEnum::ShaderBaseType ShaderBaseType) const
{
	return BitShiftUtility::IsStandFlag(ShaderBaseType, m_shaderBaseType);
}