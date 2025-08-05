#pragma once

class Transform3DUniqueComponent;

class RegisterCollisionUniqueComponent : public Component::UniqueComponentBase
{

public:

	RegisterCollisionUniqueComponent ()          = default;
	~RegisterCollisionUniqueComponent() override = default;

	uint32_t GetTypeID() const override { return ComponentID::GetTypeID<RegisterCollisionUniqueComponent>(); }

	void Init() override;

	void PostLoadInit() override;

	bool Intersects(const KdCollider::SphereInfo& TargetShape , std::list<KdCollider::CollisionResult>* Results);
	bool Intersects(const KdCollider::BoxInfo&    TargetBox   , std::list<KdCollider::CollisionResult>* Results);
	bool Intersects(const KdCollider::RayInfo&    TargetShape , std::list<KdCollider::CollisionResult>* Results);

	void ImGuiPrefabDataInspector() override;

	void           DeserializePrefabData(const nlohmann::json& Json) override;
	nlohmann::json SerializePrefabData  ()                           override;

	std::weak_ptr<KdCollider> GetCollider() { return m_collider; }

private:

	std::shared_ptr<KdCollider> m_collider = nullptr;

	std::weak_ptr<Transform3DUniqueComponent> m_transform3DUniqueComponent;

	uint32_t m_collisionTypeFlags = 0u;

};