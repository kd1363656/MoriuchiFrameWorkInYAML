#include "Transform3DUniqueComponent.h"

#include "../../../GameObject/GameObject.h"

#include "../../../Utility/Json/JsonUtility.h"

#include "../../../../System/Calculation/Calculation.h"

void Transform3DUniqueComponent::Init()
{
	m_position = Math::Vector3::Zero;
	m_rotation = Math::Quaternion::Identity;
	m_scale    = Math::Vector3::Zero;

	m_matrix = Math::Matrix::Identity;
}
void Transform3DUniqueComponent::PostLoadInit()
{

}

void Transform3DUniqueComponent::PreUpdate()
{
	const Math::Matrix translationMat_ = Math::Matrix::CreateTranslation   (m_position);
	const Math::Matrix rotationMat_    = Math::Matrix::CreateFromQuaternion(m_rotation);
	const Math::Matrix scaleMat_       = Math::Matrix::CreateScale         (m_scale   );

	if (auto parent_ = m_parent.lock())
	{
		m_matrix = scaleMat_ * translationMat_ * rotationMat_ * parent_->GetMatrix();
	}
	else
	{
		m_matrix = scaleMat_* rotationMat_* translationMat_;
	}
}

void Transform3DUniqueComponent::ImGuiSpawnDataInspector()
{
	Math::Vector3 euler_ = m_rotation.ToEuler();

	// クオータニオンをオイラー角に変換
	Calculation::QuaternionToEuler(m_rotation , euler_);

	ImGui::DragFloat3("Position", &m_position.x , 0.1f															   );
	ImGui::DragFloat3("Rotation", &euler_.x     , 1.0f , -CommonConstant::HALF_DEGREE , CommonConstant::HALF_DEGREE);
	ImGui::DragFloat3("Scale"   , &m_scale.x    , 0.1f															   );

	// 変換したオイラー角の結果をクオータニオンに変換
	Calculation::EulerToQuaternion(euler_ , m_rotation);
}

void Transform3DUniqueComponent::DeserializeSpawnData(const nlohmann::json& Json)
{
	if (Json.is_null()) { return; }
	
	if (Json.contains("Position")) { m_position = JsonUtility::JsonToVec3      (Json["Position"]); }
	if (Json.contains("Rotation")) { m_rotation = JsonUtility::JsonToQuaternion(Json["Rotation"]); }
	if (Json.contains("Scale"   )) { m_scale    = JsonUtility::JsonToVec3      (Json["Scale"   ]); }
}
nlohmann::json Transform3DUniqueComponent::SerializeSpawnData()
{
	auto json_ = nlohmann::json();

	json_["Position"] = JsonUtility::Vec3ToJson      (m_position);
	json_["Rotation"] = JsonUtility::QuaternionToJson(m_rotation);
	json_["Scale"   ] = JsonUtility::Vec3ToJson      (m_scale);

	return json_;
}