#pragma once

class SphereColliderSettingUniqueComponent : public Component::UniqueComponentBase
{

public:

	struct SphereColliderSetting
	{
		Math::Vector3 offset        = Math::Vector3::Zero;
		float         radius        = 0.0f;
		UINT          collisionType = 0u;
	};

	SphereColliderSettingUniqueComponent ()          = default;
	~SphereColliderSettingUniqueComponent() override = default;

	uint32_t GetTypeID() const override { return ComponentID::GetTypeID<SphereColliderSettingUniqueComponent>(); }

	void Init() override;

	void ImGuiPrefabDataInspector() override;

	void           DeserializePrefabData(const nlohmann::json& Json) override;
	nlohmann::json SerializePrefabData  ()                           override;

	const SphereColliderSetting& GetSphereColliderSetting() const { return m_sphereColliderSetting; }

private:

	SphereColliderSetting m_sphereColliderSetting;

};