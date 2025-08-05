#include "SphereColliderSettingUniqueComponent.h"

#include "../../../../Utility/Json/JsonUtility.h"
#include "../../../../Utility/ImGui/ImGuiUtility.h"

void SphereColliderSettingUniqueComponent::Init()
{
	m_sphereColliderSetting = {};
}

void SphereColliderSettingUniqueComponent::ImGuiPrefabDataInspector()
{
	ImGui::DragFloat3("Offset" , &m_sphereColliderSetting.offset.x , 0.1f);
	ImGui::DragFloat ("Radius" , &m_sphereColliderSetting.radius   , 0.1f);
	
	ImGuiUtility::BitShiftComboSelector("CollisionType", m_sphereColliderSetting.collisionType , ImGuiUtility::COLLIDER_CATEGORY_TYPE_LIST);
}

void SphereColliderSettingUniqueComponent::DeserializePrefabData(const nlohmann::json& Json)
{
	if (Json.is_null()) { return; }

	if (Json.contains("Offset")) { m_sphereColliderSetting.offset = JsonUtility::JsonToVec3(Json["Offset"]); }
	m_sphereColliderSetting.radius        = Json.value("Radius"        , 0.0f);
	m_sphereColliderSetting.collisionType = Json.value("CollisionType" , 0u);
}
nlohmann::json SphereColliderSettingUniqueComponent::SerializePrefabData()
{
	auto json_ = nlohmann::json();

	json_["Offset"       ] = JsonUtility::Vec3ToJson(m_sphereColliderSetting.offset);
	json_["Radius"       ] = m_sphereColliderSetting.radius;
	json_["CollisionType"] = m_sphereColliderSetting.collisionType;

	return json_;
}