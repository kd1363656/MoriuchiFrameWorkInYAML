#include "Factory.h"

#include "../GameObject/GameObject.h"

#include "../Component/Render/Shader/ShaderTypeUniqueComponent.h"
#include "../Component/Render/Model/Animation/AnimationModelUniqueComponent.h"
#include "../Component/Render/Model/Static/StaticModelUniqueComponent.h"

#include "../Component/Camera/CameraUniqueComponent.h"

#include "../Component/Transform/3D/Transform3DUniqueComponent.h"

#include "../Component/Collider/MapTile/Transform3D/MapTileTransform3DColliderUniqueComponent.h"
#include "../Component/Collider/DebugWire/CollisionDebugWireUniqueComponent.h"
#include "../Component/Collider/Register/RegisterCollisionUniqueComponent.h"
#include "../Component/Collider/Setting/Ray/RayColliderSettingUniqueComponent.h"
#include "../Component/Collider/Setting/Sphere/SphereColliderSettingUniqueComponent.h"

#include "../Scene/SceneManager.h"

void Factory::Init()
{
	RegisterComponentFactoryMethod();
}

std::shared_ptr<GameObject> Factory::CreateGameObject() const
{
	return std::make_shared<GameObject>();
}

std::shared_ptr<Component::UniqueComponentBase> Factory::CreateComponent(const std::string& CreateComponentTypeName) const
{
	auto itr_ = m_componentFactoryMethodList.find(CreateComponentTypeName);

	if (itr_ == m_componentFactoryMethodList.end())
	{
		KdDebugGUI::Instance().AddLog("Component factory method not found: %s\n", CreateComponentTypeName.c_str());
		return std::shared_ptr<Component::UniqueComponentBase>();
	}

	return itr_->second();
}

void Factory::RegisterComponentFactoryMethod()
{
#ifdef _DEBUG
	KdDebugGUI::Instance().AddLog("============ Start register gameObject factory ============\n\n");
#endif // _DEBUG

	RegisterComponentFactoryMethod<Transform3DUniqueComponent>();
	
	RegisterComponentFactoryMethod<ShaderTypeUniqueComponent>    ();
	RegisterComponentFactoryMethod<AnimationModelUniqueComponent>();
	RegisterComponentFactoryMethod<StaticModelUniqueComponent   >();

	RegisterComponentFactoryMethod<MapTileTransform3DColliderUniqueComponent>();
	RegisterComponentFactoryMethod<CollisionDebugWireUniqueComponent>        ();
	RegisterComponentFactoryMethod<RegisterCollisionUniqueComponent>         ();
	RegisterComponentFactoryMethod<RayColliderSettingUniqueComponent>        ();
	RegisterComponentFactoryMethod<SphereColliderSettingUniqueComponent>     ();

	RegisterComponentFactoryMethod<CameraUniqueComponent>();

	
#ifdef _DEBUG
	KdDebugGUI::Instance().AddLog("\n============ End register gameObject factory ==============\n\n\n\n");
#endif // _DEBUG
}