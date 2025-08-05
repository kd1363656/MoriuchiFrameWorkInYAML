#include "RayColliderSettingUniqueComponent.h"

#include "../../../../Utility/Json/JsonUtility.h"
#include "../../../../Utility/ImGui/ImGuiUtility.h"

void RayColliderSettingUniqueComponent::Init()
{
	m_rayColliderSetting = {};
	m_rayColliderSetting.direction = Math::Vector3::Down;
}

void RayColliderSettingUniqueComponent::ImGuiPrefabDataInspector()
{
	ImGui::DragFloat3("Offset" , &m_rayColliderSetting.offset.x , 0.1f);
	ImGui::DragFloat ("Range"  , &m_rayColliderSetting.range    , 0.1f);

	ImGuiUtility::DirectionComboSelector("RayDirection"  , m_rayColliderSetting.direction);
	ImGuiUtility::BitShiftComboSelector ("CollisionType" , m_rayColliderSetting.collisionType , ImGuiUtility::COLLIDER_CATEGORY_TYPE_LIST);
}

void RayColliderSettingUniqueComponent::DeserializePrefabData(const nlohmann::json& Json)
{
	if (Json.is_null()) { return; }

	if (Json.contains("Offset"   )) { m_rayColliderSetting.offset    = JsonUtility::JsonToVec3(Json["Offset"   ]); }
	if (Json.contains("Direction")) { m_rayColliderSetting.direction = JsonUtility::JsonToVec3(Json["Direction"]); }
	m_rayColliderSetting.range         = Json.value("Range"         , 0.0f);
	m_rayColliderSetting.collisionType = Json.value("CollisionType" , 0u  );
}
nlohmann::json RayColliderSettingUniqueComponent::SerializePrefabData()
{
	auto json_ = nlohmann::json();

	json_["Offset"       ] = JsonUtility::Vec3ToJson(m_rayColliderSetting.offset   );
	json_["Direction"    ] = JsonUtility::Vec3ToJson(m_rayColliderSetting.direction);
	json_["Range"        ] = m_rayColliderSetting.range;
	json_["CollisionType"] = m_rayColliderSetting.collisionType;

	return json_;
}