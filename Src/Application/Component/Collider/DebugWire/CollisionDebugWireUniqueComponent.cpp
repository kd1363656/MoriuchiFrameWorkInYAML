#include "CollisionDebugWireUniqueComponent.h"

void CollisionDebugWireUniqueComponent::DrawDebug()
{
	if (!m_debugWire) { return; }

	m_debugWire->Draw();
}

void CollisionDebugWireUniqueComponent::Init()
{
	m_debugWire = nullptr;

	if (!m_debugWire)
	{
		m_debugWire = std::make_shared<KdDebugWireFrame>();
	}
}

void CollisionDebugWireUniqueComponent::AddDebugWire(const KdCollider::RayInfo& RayInfo, const Math::Color& Color = kWhiteColor)
{
	// デバックワイヤーがしっかりとインスタンス化されていてデバック情報を飛ばす場所がしっかり決まっていたら実行
	if (!m_debugWire                        ) { return; }
	if (RayInfo.m_dir == Math::Vector3::Zero) { return; }

	m_debugWire->AddDebugLine(RayInfo.m_pos , RayInfo.m_dir , RayInfo.m_range , Color);
}
void CollisionDebugWireUniqueComponent::AddDebugWire(const KdCollider::SphereInfo& SphereInfo, const Math::Color& Color = kWhiteColor)
{
	if (!m_debugWire) { return; }
	
	m_debugWire->AddDebugSphere(SphereInfo.m_sphere.Center , SphereInfo.m_sphere.Radius , Color);
}