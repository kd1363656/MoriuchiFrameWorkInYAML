#pragma once
#include "../../Utility/Common/CommonEnum.h"

class RenderUniqueComponentBase : public Component::UniqueComponentBase
{

public:

	RenderUniqueComponentBase ()          = default;
	~RenderUniqueComponentBase() override = default;

	uint32_t GetBaseTypeID() const override { return ComponentID::GetTypeID<RenderUniqueComponentBase>(); }

	virtual void Draw(const CommonEnum::ShaderBaseType   Type) {/*　必要に応じてオーバーライドしてください */}

};