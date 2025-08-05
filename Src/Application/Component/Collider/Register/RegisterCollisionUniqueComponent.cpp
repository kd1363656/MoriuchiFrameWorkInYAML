#include "RegisterCollisionUniqueComponent.h"

#include "../../../GameObject/GameObject.h"

#include "../../Render/Model/Animation/AnimationModelUniqueComponent.h"
#include "../../Render/Model/Static/StaticModelUniqueComponent.h"

#include "../../Transform/3D/Transform3DUniqueComponent.h"

#include "../../../Utility/ImGui/ImGuiUtility.h"

void RegisterCollisionUniqueComponent::Init()
{
	m_collisionTypeFlags = 0u;
}
void RegisterCollisionUniqueComponent::PostLoadInit()
{
	if (!m_collider)
	{
		m_collider = std::make_shared<KdCollider>();
	}

	// 当たり判定の種類が定義されていなければ登録処理をしない
	if (m_collisionTypeFlags == 0u) { return; }
	if (!m_collider               ) { return; }

	if (auto owner_ = GetOwner())
	{
		// アニメーションモデルだった場合の登録
		if (auto animationModelUniqueComponent_ = owner_->GetComponent<AnimationModelUniqueComponent>().lock())
		{
			// モデルデータを取得
			auto modelWork_ = animationModelUniqueComponent_->GetModelWork().lock();
			if (!modelWork_) { return; }

			m_collider->RegisterCollisionShape
			(
				"AnimationModel"	 ,
				modelWork_           , 
				m_collisionTypeFlags
			);
		}

		if (auto staticModelUniqueComponent_ = owner_->GetComponent<StaticModelUniqueComponent>().lock())
		{
			auto modelData_ = staticModelUniqueComponent_->GetModelData().lock();
			if (!modelData_) { return; }

			m_collider->RegisterCollisionShape
			(
				"StaticModel"       ,
				modelData_          ,
				m_collisionTypeFlags
			);
		}

		// 行列のコンポーネントをセット
		m_transform3DUniqueComponent = owner_->GetComponent<Transform3DUniqueComponent>();
	}
}

bool RegisterCollisionUniqueComponent::Intersects(const KdCollider::SphereInfo& TargetShape, std::list<KdCollider::CollisionResult>* Results)
{
	auto transform3DUniqueComponent_ = m_transform3DUniqueComponent.lock();
	if (!transform3DUniqueComponent_) { return false; }
	if (!m_collider                 ) { return false; }

	return m_collider->Intersects(TargetShape, transform3DUniqueComponent_->GetMatrix() , Results);
}
bool RegisterCollisionUniqueComponent::Intersects(const KdCollider::BoxInfo& TargetBox, std::list<KdCollider::CollisionResult>* Results)
{
	auto transform3DUniqueComponent_ = m_transform3DUniqueComponent.lock();
	if (!transform3DUniqueComponent_) { return false; }
	if (!m_collider			        ) { return false; }

	return m_collider->Intersects(TargetBox , transform3DUniqueComponent_->GetMatrix(), Results);
}
bool RegisterCollisionUniqueComponent::Intersects(const KdCollider::RayInfo& TargetShape, std::list<KdCollider::CollisionResult>* Results)
{
	auto transform3DUniqueComponent_ = m_transform3DUniqueComponent.lock();
	if (!transform3DUniqueComponent_) { return false; }
	if (!m_collider			        ) { return false; }

	return m_collider->Intersects(TargetShape , transform3DUniqueComponent_->GetMatrix(), Results);
}

void RegisterCollisionUniqueComponent::ImGuiPrefabDataInspector()
{
	ImGuiUtility::BitShiftComboSelector("CollisionType", m_collisionTypeFlags, ImGuiUtility::COLLIDER_CATEGORY_TYPE_LIST);
}

void RegisterCollisionUniqueComponent::DeserializePrefabData(const nlohmann::json& Json)
{
	if (Json.is_null()) { return; }

	m_collisionTypeFlags = Json.value("CollisionType", 0u);
}
nlohmann::json RegisterCollisionUniqueComponent::SerializePrefabData()
{
	auto json_ = nlohmann::json();

	json_["CollisionType"] = m_collisionTypeFlags;

	return json_;
}