#include "MapTileTransform3DColliderUniqueComponent.h"

#include "../../../../GameObject/GameObject.h"

#include "../../Register/RegisterCollisionUniqueComponent.h"

#include "../../../../Scene/SceneManager.h"
#include "../../../../Scene/BaseScene/BaseScene.h"

#include "../../../Transform/3D/Transform3DUniqueComponent.h"

#include "../../DebugWire/CollisionDebugWireUniqueComponent.h"

#include "../../../../Utility/BitShift/BitShiftUtility.h"

#include "../../Setting/Ray/RayColliderSettingUniqueComponent.h"
#include "../../Setting/Sphere/SphereColliderSettingUniqueComponent.h"

void MapTileTransform3DColliderUniqueComponent::PostLoadInit()
{
	if (auto owner_ = GetOwner())
	{
		m_transform3DUniqueComponent = owner_->GetComponent<Transform3DUniqueComponent>();

		m_collisionDebugWireUniqueComponent = owner_->GetComponent<CollisionDebugWireUniqueComponent>();

		m_rayColliderSettingUniqueComponent    = owner_->GetComponent<RayColliderSettingUniqueComponent>   ();
		m_sphereColliderSettingUniqueComponent = owner_->GetComponent<SphereColliderSettingUniqueComponent>();
	}
}

void MapTileTransform3DColliderUniqueComponent::PostUpdate()
{
	auto transform3DUniqueComponent_ = m_transform3DUniqueComponent.lock();

	auto rayColliderSettingUniqueComponent_    = m_rayColliderSettingUniqueComponent.lock   ();
	auto sphereColliderSettingUniqueComponent_ = m_sphereColliderSettingUniqueComponent.lock();

	auto scene_ = SceneManager::GetInstance().GetCurrentScene().lock();

	// ヌルチェックしてるだけ
	if (!transform3DUniqueComponent_          ) { return; }
	if (!rayColliderSettingUniqueComponent_   ) { return; }
	if (!sphereColliderSettingUniqueComponent_) { return; }
	if (!scene_                               ) { return; }

	// デバックワイヤー表示用コンポーネント
	auto collisionDebugWireUniqueComponent_ = m_collisionDebugWireUniqueComponent.lock();

	// レイによる処理
	{
		KdCollider::RayInfo rayInfo_ = {};

		// レイの設定
		rayInfo_.m_pos   = transform3DUniqueComponent_->GetPosition();
		rayInfo_.m_pos  += rayColliderSettingUniqueComponent_->GetRayColliderSetting().offset;
		rayInfo_.m_range = rayColliderSettingUniqueComponent_->GetRayColliderSetting().range;
		rayInfo_.m_dir   = rayColliderSettingUniqueComponent_->GetRayColliderSetting().direction;
		rayInfo_.m_type  = rayColliderSettingUniqueComponent_->GetRayColliderSetting().collisionType;

		// 地形と衝突するフラグがあるかどうかをチェックなければ処理を行わない
		if (!BitShiftUtility::IsStandFlag(KdCollider::Type::TypeGround, rayInfo_.m_type)) { return; }

		// デバックワイヤーの追加
		if (collisionDebugWireUniqueComponent_)
		{
			collisionDebugWireUniqueComponent_->AddDebugWire(rayInfo_, kWhiteColor);
		}

		std::list<KdCollider::CollisionResult> resultList_;

		// コライダーコンポーネントから衝突判定を取得する
		for (auto& gameObject_ : scene_->GetGameObjectList())
		{
			auto registerCollisionUniqueComponent_ = gameObject_->GetComponent<RegisterCollisionUniqueComponent>().lock();
			if (!registerCollisionUniqueComponent_) { continue; }

			registerCollisionUniqueComponent_->Intersects(rayInfo_ , &resultList_);
		}

		Math::Vector3 hitPos_     = Math::Vector3::Zero;
		float         maxOverLap_ = 0.0f;
		bool          hit_        = false;

		for (const auto& result_ : resultList_)
		{
			// レイの重なり値が大きいほど衝突距離が近いオブジェクト
			if (maxOverLap_ < result_.m_overlapDistance)
			{
				hitPos_     = result_.m_hitPos;
				maxOverLap_ = result_.m_overlapDistance;
				hit_        = true;
			}
		}

		if (hit_)
		{
			// Y座標だけ調整
			transform3DUniqueComponent_->SetPositionY(hitPos_.y);
		}
	}

	// 球判定
	{
		// レイの設定
		KdCollider::SphereInfo sphereInfo_ = {};

		sphereInfo_.m_sphere.Center    = transform3DUniqueComponent_->GetPosition();
		sphereInfo_.m_sphere.Center.y += sphereColliderSettingUniqueComponent_->GetSphereColliderSetting().offset.y;
		sphereInfo_.m_sphere.Radius    = sphereColliderSettingUniqueComponent_->GetSphereColliderSetting().radius;
		sphereInfo_.m_type             = sphereColliderSettingUniqueComponent_->GetSphereColliderSetting().collisionType;

		// 地形と衝突するフラグがあるかどうかをチェックなければ処理を行わない
		if (!BitShiftUtility::IsStandFlag(KdCollider::Type::TypeGround, sphereInfo_.m_type)) { return; }

		// デバックワイヤーの追加
		if (collisionDebugWireUniqueComponent_)
		{
			collisionDebugWireUniqueComponent_->AddDebugWire(sphereInfo_ , kWhiteColor);
		}

		std::list<KdCollider::CollisionResult> resultList_;

		for (const auto& gameObject_ : scene_->GetGameObjectList())
		{
			auto registerCollisionUniqueComponent_ = gameObject_->GetComponent<RegisterCollisionUniqueComponent>().lock();
			if (!registerCollisionUniqueComponent_) { continue; }

			registerCollisionUniqueComponent_->Intersects(sphereInfo_ , &resultList_);
		}

		Math::Vector3 hitDirection_ = Math::Vector3::Zero;
		float         maxOverLap_   = 0.0f;
		bool          hit_          = false;

		for (const auto& result_ : resultList_)
		{
			if (maxOverLap_ < result_.m_overlapDistance)
			{
				maxOverLap_   = result_.m_overlapDistance;
				hitDirection_ = result_.m_hitDir;
				hit_          = true;
			}
		}

		if(hit_)
		{
			const Math::Vector3 position_ = hitDirection_ * maxOverLap_ + transform3DUniqueComponent_->GetPosition();
			transform3DUniqueComponent_->SetPosition(position_);
		}
	}
}