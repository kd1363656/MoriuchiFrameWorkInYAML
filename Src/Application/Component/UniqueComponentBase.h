#pragma once
#include "Component.h"

// ゲームオブジェクトに持たせることを想定したコンポーネントの基底クラス
// "ComponentOwnedBase"にはゲームオブジェクトのポインタを持たせずこの"ComponentOwnedBase"にのみ持たせることで
// "ComponentCommonBehaviorBase"に必要なコンポーネントの情報を与える唯一のコンポーネントになるので保守性が高くなる
class Component::UniqueComponentBase
{
public:

	UniqueComponentBase         () = default;
	virtual ~UniqueComponentBase() = default;

	// "GetTypeID"では
	virtual uint32_t GetTypeID    () const = 0;
	// 中間基底クラスがなければ派生クラスのコンポーネントの"ID"を返す
	virtual uint32_t GetBaseTypeID() const { return GetTypeID(); }
	
	// "PostLoadInit"は"Json"で読み込んだデータを読み込んだあとにする
	virtual void Init        () { /* 必要に応じてオーバーライドしてください */ };
	virtual void PostLoadInit() { /* 必要に応じてオーバーライドしてください */ };
	
	virtual void PreUpdate () { /* 必要に応じてオーバーライドしてください */ }
	virtual void Update    () { /* 必要に応じてオーバーライドしてください */ }
	virtual void PostUpdate() { /* 必要に応じてオーバーライドしてください */ }

	virtual void ImGuiSpawnDataInspector () { /* 必要に応じてオーバーライドしてください */ }
	virtual void ImGuiPrefabDataInspector() { /* 必要に応じてオーバーライドしてください */ }

	virtual void DeserializeSpawnData (const nlohmann::json& Json) { /* 必要に応じてオーバーライドしてください */ }
	virtual void DeserializePrefabData(const nlohmann::json& Json) { /* 必要に応じてオーバーライドしてください */ }

	virtual nlohmann::json SerializeSpawnData (){ return nlohmann::json(); }
	virtual nlohmann::json SerializePrefabData(){ return nlohmann::json(); }
	
	std::string_view GetTypeName() const { return m_typeName; }

	bool GetIsDeleteRequested()const { return m_isDeleteRequested; }

	void SetOwner(std::weak_ptr<GameObject> Set) { m_owner = Set; }

	void SetTypeName(const std::string& TypeName) { m_typeName = TypeName; }

	void SetIsDeleteRequested(bool Set) { m_isDeleteRequested = Set; }

protected:
	
	std::shared_ptr<GameObject> GetOwner()const { return m_owner.lock(); }
	
private:
	
	std::weak_ptr<GameObject> m_owner;
	
	std::string m_typeName = "";
	
	bool m_isDeleteRequested = false;

};

class ComponentID
{

public:

	template <class ComponentType>
		requires std::derived_from<ComponentType, Component::UniqueComponentBase>
	static inline uint32_t GetTypeID()
	{
		static uint32_t id_ = GenerateTypeID();
		return id_;
	}

private:

	static inline uint32_t GenerateTypeID()
	{
		static uint32_t id_ = 0u;
		return id_++;
	}

};