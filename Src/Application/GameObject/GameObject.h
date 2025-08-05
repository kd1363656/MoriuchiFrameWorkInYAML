#pragma once
#include "../Utility/Common/CommonStruct.h"
#include "../Utility/Common/CommonConstant.h"
#include "../Utility/Common/CommonEnum.h"

// "Prefab"をダウンロードできるように"Player,Goblin,Skelton"か判別できるようにあとで作る

class GameObject : public std::enable_shared_from_this<GameObject>
{
public:

	GameObject () = default;
	~GameObject() = default;

	void Init        ();
	void PostLoadInit() const;

	void PreUpdate ();
	void Update    () const;
	void PostUpdate() const;

	void Deserialize(const std::string_view PrefabName , const nlohmann::json& SpawnJsonData, const nlohmann::json& PrefabJsonData);
	
	nlohmann::json SerializeSpawnData ();
	nlohmann::json SerializePrefabData();
	
	void DeleteRequestedComponent();

	// 存在しないコンポーネントのみを追加
	// "ImGui"で作製したときにコポーネントを取り付ける
	void AttachComponent(const std::string& WantAttachComponent);
	void AddComponent(std::shared_ptr<Component::UniqueComponentBase> WantAdd);

	template <class ComponentType>
		requires std::derived_from<ComponentType , Component::UniqueComponentBase>
	std::weak_ptr<ComponentType> GetComponent() const
	{
		const uint32_t id_ = ComponentID::GetTypeID<ComponentType>();
	
		if(auto itr_  = m_componentList.find(id_);
		        itr_ != m_componentList.end()   )
		{
			return std::static_pointer_cast<ComponentType>(itr_->second);
		}

		return std::weak_ptr<ComponentType>();
	}

	// コンポーネントを取得()
	template <class ComponentType>
		requires std::derived_from<ComponentType , Component::UniqueComponentBase>
	std::weak_ptr<ComponentType> GetBaseComponent() const
	{
		const uint32_t id_ = ComponentID::GetTypeID<ComponentType>();
	
		if(auto itr_  = m_baseComponentList.find(id_);
		        itr_ != m_baseComponentList.end()   )
		{
			if (auto base_ = itr_->second.lock())
			{
				return std::static_pointer_cast<ComponentType>(base_);
			}
		}

		return std::weak_ptr<ComponentType>();
	}

	const std::unordered_map<uint32_t, std::shared_ptr<Component::UniqueComponentBase>>& GetComponentList() const { return m_componentList; }

	std::string_view GetPrefabName() const { return m_prefabName; }

	bool GetIsDeleteRequested() const { return m_deleteRequested; }

	void SetPrefabName(const std::string& Set) { m_prefabName = Set; }

	void SetCategoryType(uint32_t Set) { m_categoryType = Set; }

	void SetIsDeleteRequested(bool Set) { m_deleteRequested = Set; }

private:

	std::unordered_map<uint32_t, std::shared_ptr<Component::UniqueComponentBase>> m_componentList;
	std::unordered_map<uint32_t, std::weak_ptr  <Component::UniqueComponentBase>> m_baseComponentList;
	
	// "Prefab"で取得した"Json"ファイルをゲームオブジェクトに読み込む際のキーとして使う
	// ビットシフトで実現したかったが詳細なプレハブ情報を扱うならビットシフトの"32"個の上限を大きく超過する
	// だから柔軟性を考慮して"std::string"を使用
	std::string m_prefabName = CommonConstant::STRING_UNKNOWN;

	// ゲームオブジェクトのカテゴリー識別用のキー
	// 全体のリストを操作するのではなく、カテゴリーごとのリストから効率的にアクセスするために使用
	uint32_t m_categoryType = 0u;

	bool m_deleteRequested = false;
};