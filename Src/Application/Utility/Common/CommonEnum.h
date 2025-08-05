#pragma once

namespace CommonEnum
{

	enum class GameObjectCategoryType
	{
		// カメラ
		Camera = 1 << 0 ,
	
		// "Actor"
		Player = 1 << 1 ,
		Enemy  = 1 << 2 ,
		Boss   = 1 << 3 ,
	
		// "Map"
		MapTile    = 1 << 4 ,
		BackGround = 1 << 5 ,
		Decoration = 1 << 6 ,
	
		// "UI"
		UI = 1 << 7 ,
	};

	// どのような描画を行うのかを設定するTypeID：Bitフラグで複数指定可能
	enum class ShaderBaseType
	{
		Lit                       = 1 << 0 ,
		UnLit                     = 1 << 1 ,
		Bright                    = 1 << 2 ,
		Effect                    = 1 << 3 ,
		UI                        = 1 << 4 ,
		Sprite                    = 1 << 5 ,
		GenerateDepthMapFromLight = 1 << 6 ,
	};
}