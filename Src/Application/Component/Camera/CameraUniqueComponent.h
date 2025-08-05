#pragma once

class Transform3DUniqueComponent;

class CameraUniqueComponent : public Component::UniqueComponentBase
{

public:

	CameraUniqueComponent ()          = default;
	~CameraUniqueComponent() override = default;

	uint32_t GetTypeID() const override { return ComponentID::GetTypeID<CameraUniqueComponent>(); }

	void PreDraw();

	void Init        () override;
	void PostLoadInit() override;

	void ImGuiSpawnDataInspector () override;
	
	void           DeserializeSpawnData(const nlohmann::json& Json) override; 
	nlohmann::json SerializeSpawnData  ()                           override;

private:

	std::weak_ptr<Transform3DUniqueComponent> m_transform3DUniqueComponent;

	std::shared_ptr<KdCamera> m_camera = nullptr;

	float m_fieldOfView = 0.0f;
};