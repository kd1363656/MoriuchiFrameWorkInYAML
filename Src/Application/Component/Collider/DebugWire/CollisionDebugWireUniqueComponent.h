#pragma once

class CollisionDebugWireUniqueComponent : public Component::UniqueComponentBase
{

public:

	CollisionDebugWireUniqueComponent ()          = default;
	~CollisionDebugWireUniqueComponent() override = default;

	uint32_t GetTypeID() const override { return ComponentID::GetTypeID<CollisionDebugWireUniqueComponent>(); }

	void DrawDebug();

	void Init() override;

	std::weak_ptr<KdDebugWireFrame> GetDebugWier() { return m_debugWire; }

	void AddDebugWire(const KdCollider::RayInfo&    RayInfo    , const Math::Color& Color);
	void AddDebugWire(const KdCollider::SphereInfo& SphereInfo , const Math::Color& Color);

private:

	std::shared_ptr<KdDebugWireFrame> m_debugWire = nullptr;

};