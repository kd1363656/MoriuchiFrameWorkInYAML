#pragma once
#include "Component.h"

// ゲームオブジェクトの直下に置かず、何個も生成したい
class Component::MultipleComponentBase : public std::enable_shared_from_this<Component::MultipleComponentBase>
{
public:

	MultipleComponentBase         () = default;
	virtual ~MultipleComponentBase() = default;

	// "PostLoadInit"は"Json"で読み込んだデータを読み込んだあとにする
	virtual void Init        () { /*　必要に応じてオーバーライドしてください */ }
	virtual void PostLoadInit() { /*　必要に応じてオーバーライドしてください */ }
	
	virtual void PreUpdate () { /*　必要に応じてオーバーライドしてください */ }
	virtual void Update    () { /*　必要に応じてオーバーライドしてください */ }
	virtual void PostUpdate() { /*　必要に応じてオーバーライドしてください */ }

	virtual void ImGuiSpawnDataInspector () { /*　必要に応じてオーバーライドしてください */ }
	virtual void ImGuiPrefabDataInspector() { /*　必要に応じてオーバーライドしてください */ }

	virtual void DeserializeSpawnData (const nlohmann::json& Json) { /*　必要に応じてオーバーライドしてください */ }
	virtual void DeserializePrefabData(const nlohmann::json& Json) { /*　必要に応じてオーバーライドしてください */ }

	virtual nlohmann::json SerializeSpawnData (){ return nlohmann::json(); }
	virtual nlohmann::json SerializePrefabData(){ return nlohmann::json(); }
	
	std::string_view GetTypeName() const { return m_typeName; }

private:
	
	std::string m_typeName = "";
	
};