#pragma once

class Transform3DUniqueComponent;

class CollisionDebugWireUniqueComponent;
class SphereColliderSettingUniqueComponent;
class RayColliderSettingUniqueComponent;

class MapTileTransform3DColliderUniqueComponent : public Component::UniqueComponentBase
{

public:

	MapTileTransform3DColliderUniqueComponent ()          = default;
	~MapTileTransform3DColliderUniqueComponent() override = default;

	uint32_t GetTypeID() const override { return ComponentID::GetTypeID<MapTileTransform3DColliderUniqueComponent>(); }

	void PostLoadInit() override;

	void PostUpdate() override;

private:

	std::weak_ptr<Transform3DUniqueComponent> m_transform3DUniqueComponent;

	std::weak_ptr<CollisionDebugWireUniqueComponent> m_collisionDebugWireUniqueComponent;

	std::weak_ptr<SphereColliderSettingUniqueComponent> m_sphereColliderSettingUniqueComponent;
	std::weak_ptr<RayColliderSettingUniqueComponent>    m_rayColliderSettingUniqueComponent;

};