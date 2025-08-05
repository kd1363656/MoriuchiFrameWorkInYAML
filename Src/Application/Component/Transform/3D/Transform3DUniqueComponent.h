#pragma once

class Transform3DUniqueComponent : public Component::UniqueComponentBase
{

public:

	Transform3DUniqueComponent ()          = default;
	~Transform3DUniqueComponent() override = default;

	uint32_t GetTypeID() const override { return ComponentID::GetTypeID<Transform3DUniqueComponent>(); }

	void Init        () override;
	void PostLoadInit() override;

	void PreUpdate() override;

	void ImGuiSpawnDataInspector() override;
	
	void DeserializeSpawnData(const nlohmann::json& Json) override;
	
	nlohmann::json SerializeSpawnData() override;
	
	const Math::Matrix& GetMatrix() const { return m_matrix; }

	const Math::Vector3& GetPosition()const { return m_position; }

	void SetPosition(const Math::Vector3 Set) { m_position = Set; }

	void SetPositionY(const float Set) { m_position.y = Set; }

private:

	std::weak_ptr<Transform3DUniqueComponent> m_parent;

	std::string m_parentGameObjectName = "";

	Math::Vector3    m_position = Math::Vector3::Zero;
	Math::Quaternion m_rotation = Math::Quaternion::Identity;
	Math::Vector3    m_scale    = Math::Vector3::One;

	Math::Matrix m_matrix = Math::Matrix::Identity;
};