#pragma once
#include "../Common/CommonConstant.h"
#include "../Common/CommonStruct.h"
#include "../Common/CommonEnum.h"

#include "../../main.h"

namespace ImGuiUtility
{
	bool SelectFolderPath(const char* Label , std::string& FolderPath);
	
	void BitShiftComboSelector       (const char* Label , uint32_t& Flag , const std::vector<CommonStruct::BitShiftList>& List);
	void BitShiftRadioButtonSelector (const char* Label , uint32_t& Flag , const std::vector<CommonStruct::BitShiftList>& List);

	void DirectionComboSelector(const char* Label , Math::Vector3& Direction);

	void DrawSeparate();

	const char* ConvertEnumListToString(const uint32_t& Flag , const std::vector<CommonStruct::BitShiftList>& List);

	// "ImGui"用のリストのため"static"変数を定義
	static const std::vector<CommonStruct::BitShiftList> SHADER_BASE_TYPE_LIST =
	{
		{ "Lit"                       , static_cast<uint32_t>(CommonEnum::ShaderBaseType::Lit)					     },
		{ "UnLit"                     , static_cast<uint32_t>(CommonEnum::ShaderBaseType::UnLit)                     },
		{ "Bright"                    , static_cast<uint32_t>(CommonEnum::ShaderBaseType::Bright)                    },
		{ "UI"                        , static_cast<uint32_t>(CommonEnum::ShaderBaseType::UI)						 },
		{ "Sprite"                    , static_cast<uint32_t>(CommonEnum::ShaderBaseType::Sprite)					 },
		{ "GenerateDepthFromMapLight" , static_cast<uint32_t>(CommonEnum::ShaderBaseType::GenerateDepthMapFromLight) }
	};

	static const std::vector<CommonStruct::BitShiftList> GAME_OBJECT_CATEGORY_TYPE_LIST =
	{
		{"Camera"     , static_cast<uint32_t>(CommonEnum::GameObjectCategoryType::Camera)     } ,

		{"Player"     , static_cast<uint32_t>(CommonEnum::GameObjectCategoryType::Player)     } ,
		{"Enemy"      , static_cast<uint32_t>(CommonEnum::GameObjectCategoryType::Enemy)      } ,
		{"Boss"       , static_cast<uint32_t>(CommonEnum::GameObjectCategoryType::Boss)       } ,

		{"MapTile"    , static_cast<uint32_t>(CommonEnum::GameObjectCategoryType::MapTile)    } ,
		{"BackGround" , static_cast<uint32_t>(CommonEnum::GameObjectCategoryType::BackGround) } ,
		{"Decoration" , static_cast<uint32_t>(CommonEnum::GameObjectCategoryType::Decoration) } ,

		{"UI"         , static_cast<uint32_t>(CommonEnum::GameObjectCategoryType::UI)         }
	};

	static const std::vector<CommonStruct::BitShiftList> COLLIDER_CATEGORY_TYPE_LIST =
	{
		{ "TypeGround"     , static_cast<uint32_t>(KdCollider::TypeGround     ) } , 
		{ "TypeBump"       , static_cast<uint32_t>(KdCollider::TypeBump       ) } ,
		{ "TypeDamage"     , static_cast<uint32_t>(KdCollider::TypeDamage     ) } ,
		{ "TypeDamageLine" , static_cast<uint32_t>(KdCollider::TypeDamageLine ) } ,
		{ "TypeSight"      , static_cast<uint32_t>(KdCollider::TypeSight      ) } ,
		{ "TypeEvent"      , static_cast<uint32_t>(KdCollider::TypeEvent      ) } ,
		{ "TypeEvent"      , static_cast<uint32_t>(KdCollider::TypeEvent      ) } ,
	};

	static const std::vector<CommonStruct::DirectionList> DIRECTION_LIST =
	{
		{ "Up"       , Math::Vector3::Up       } ,
		{ "Down"     , Math::Vector3::Down     } , 
		{ "Right"    , Math::Vector3::Right    } ,
		{ "Left"     , Math::Vector3::Left     } ,
		{ "Forward"  , Math::Vector3::Forward  } ,
		{ "Backward" , Math::Vector3::Backward } ,
	};

	static const int MAX_TEXT_BUFFER = 256u;
}