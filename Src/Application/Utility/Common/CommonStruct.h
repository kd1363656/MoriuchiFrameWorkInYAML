#pragma once

namespace CommonStruct
{
	struct StringHash
	{
		// "C++14"以降で追加された"TransparentLookUp"を生かした設計手法
		using is_transparent = void;

		size_t operator()(const std::string& Key) const { return std::hash<std::string>     {}(Key); }
		size_t operator()(std::string_view   Key) const { return std::hash<std::string_view>{}(Key); }
		size_t operator()(const char*        Key) const { return std::hash<std::string_view>{}(Key); }
	};

	struct BitShiftList
	{
		const char* label = "";
		uint32_t    type  = 0u;
	};

	struct DirectionList
	{
		const char*   label         = "";
		Math::Vector3 directionType = Math::Vector3::Zero;
	};

	struct PrefabRegistrationData
	{
		std::string prefabName      = "";
		std::string prefabFilePath  = "";
		uint32_t    categoryType    = 0u;
		bool        deleteRequested = false;
	};

	struct PrefabSaveAndLoadFilePath
	{
		std::string filePath = "";
		bool deleteRequested = false;
	};

	struct WindowSize
	{
		int width  = 0;
		int height = 0;
	};
}