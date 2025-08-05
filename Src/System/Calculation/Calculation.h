#pragma once

namespace Calculation
{

	// クオータニオンからオイラー角(度)に戻す
	inline void QuaternionToEuler(const Math::Quaternion& Quaternion , Math::Vector3& ConvertedValue)
	{
		Math::Vector3 radian_ = Quaternion.ToEuler();

		ConvertedValue = Math::Vector3
		(
			DirectX::XMConvertToDegrees(radian_.x),
			DirectX::XMConvertToDegrees(radian_.y),
			DirectX::XMConvertToDegrees(radian_.z)
		);
	}
	
	// オイラー角(度)からクオータニオンに変換
	inline void EulerToQuaternion(const Math::Vector3& Euler , Math::Quaternion& Quaternion)
	{
		Quaternion = Math::Quaternion::CreateFromYawPitchRoll
		(
			DirectX::XMConvertToRadians(Euler.y) ,
			DirectX::XMConvertToRadians(Euler.x) ,
			DirectX::XMConvertToRadians(Euler.z) 
		);
	}

	inline void SynthesizeScaleThenRotateThenTranslation(const Math::Vector3& Scale , const Math::Quaternion& Rotation , const Math::Vector3& Translation , Math::Matrix& Matrix)
	{
		const Math::Matrix scaleMat_    = Math::Matrix::CreateScale         (Scale      );
		const Math::Matrix rotationMat_ = Math::Matrix::CreateFromQuaternion(Rotation   );
		const Math::Matrix transMat_    = Math::Matrix::CreateTranslation   (Translation);
	
		Matrix = scaleMat_ * rotationMat_ * transMat_;
	}

	inline void SynthesizeRotateThenTranslation(const Math::Quaternion& Rotation , const Math::Vector3& Translation , Math::Matrix& Matrix)
	{
		const Math::Matrix rotationMat_ = Math::Matrix::CreateFromQuaternion(Rotation   );
		const Math::Matrix transMat_    = Math::Matrix::CreateTranslation   (Translation);
	
		Matrix = rotationMat_ * transMat_;
	}
}