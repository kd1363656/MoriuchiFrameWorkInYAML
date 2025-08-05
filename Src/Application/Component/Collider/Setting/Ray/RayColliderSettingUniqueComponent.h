#pragma once

class RayColliderSettingUniqueComponent : public Component::UniqueComponentBase
{

public:

	struct RayColliderSetting
	{
		Math::Vector3 offset        = Math::Vector3::Zero;
		Math::Vector3 direction     = Math::Vector3::Down;
		float         range         = 1.0f;
		UINT          collisionType = 0u;
	};

	RayColliderSettingUniqueComponent ()          = default;
	~RayColliderSettingUniqueComponent() override = default;

	uint32_t GetTypeID() const override { return ComponentID::GetTypeID<RayColliderSettingUniqueComponent>(); }

	void Init() override;

	void ImGuiPrefabDataInspector() override;

	void           DeserializePrefabData(const nlohmann::json& Json) override;
	nlohmann::json SerializePrefabData  ()                           override;

	const RayColliderSetting& GetRayColliderSetting() const { return m_rayColliderSetting; }

private:

	RayColliderSetting m_rayColliderSetting;

};