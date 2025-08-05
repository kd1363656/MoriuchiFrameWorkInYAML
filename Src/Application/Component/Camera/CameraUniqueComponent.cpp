#include "CameraUniqueComponent.h"

#include "../Transform/3D/Transform3DUniqueComponent.h"

#include "../../GameObject/GameObject.h"

#include "../../Utility/Common/CommonConstant.h"
#include "../../Utility/Json/JsonUtility.h"

#include "../../../System/Calculation/Calculation.h"

void CameraUniqueComponent::PreDraw()
{
	auto transform3DUniqueComponent_ = m_transform3DUniqueComponent.lock();

	if (!transform3DUniqueComponent_) { return; }
	if (!m_camera                   ) { return; }

	m_camera->SetCameraMatrix(transform3DUniqueComponent_->GetMatrix());
	m_camera->SetToShader();
}

void CameraUniqueComponent::Init()
{
	m_camera = nullptr;

	m_fieldOfView = CommonConstant::CAMERA_DEFAULT_FIELD_OF_VIEW;
}
void CameraUniqueComponent::PostLoadInit()
{
	if (auto gameObject_ = GetOwner())
	{
		m_transform3DUniqueComponent = gameObject_->GetComponent<Transform3DUniqueComponent>();
	}

	if (!m_camera)
	{
		m_camera = std::make_shared<KdCamera>();
		m_camera->SetProjectionMatrix(m_fieldOfView);
	}
}

void CameraUniqueComponent::ImGuiSpawnDataInspector()
{
	ImGui::DragFloat("FiledOfView" , &m_fieldOfView , 0.1f , 1.0f , 89.0f);
}

void CameraUniqueComponent::DeserializeSpawnData(const nlohmann::json& Json)
{
	if(Json.is_null()) { return; }

	m_fieldOfView = Json.value("FiledOfView" , CommonConstant::CAMERA_DEFAULT_FIELD_OF_VIEW);
}
nlohmann::json CameraUniqueComponent::SerializeSpawnData()
{
	auto json_ = nlohmann::json();
	
	json_["FiledOfView"] = m_fieldOfView;

	return json_;
}