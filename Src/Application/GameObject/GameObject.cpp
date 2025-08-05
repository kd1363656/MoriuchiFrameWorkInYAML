#include "GameObject.h"

#include "../Factory/Factory.h"

#include "../Scene/SceneManager.h"
#include "../Scene/BaseScene/BaseScene.h"

#include "../Resource/ResourceController.h"
#include "../Resource/Prefab/PrefabController.h"
#include "../Resource/Prefab/Prefab.h"

#include "../Utility/Json/JsonUtility.h"

void GameObject::Init()
{
	for (const auto& [key_ , value_] : m_componentList)
	{
		value_->Init();
		value_->SetOwner(shared_from_this());
	}

	// ゲームオブジェク都の名前を初期化

	m_deleteRequested = false;
}
void GameObject::PostLoadInit() const
{
	for (const auto& [key_, value_] : m_componentList)
	{
		value_->PostLoadInit();
	}
}

void GameObject::PreUpdate()
{
	// 必要のないコンポーネントを削除
	DeleteRequestedComponent();

	for (const auto& [key_, value_] : m_componentList)
	{
		value_->PreUpdate();
	}
}
void GameObject::Update() const
{
	for (const auto& [key_, value_] : m_componentList)
	{
		value_->Update();
	}
}
void GameObject::PostUpdate() const
{
	for (const auto& [key_, value_] : m_componentList)
	{
		value_->PostUpdate();
	}
}

void GameObject::Deserialize(const std::string_view PrefabName, const nlohmann::json& SpawnJsonData, const nlohmann::json& PrefabJsonData)
{
	if (PrefabJsonData.is_null()) { return; }
	if (SpawnJsonData.is_null ()) { return; }

	// ローカル変数でキャッシュリストを作ることで"SpawnDataJson" , "PrefabDataJson" , どちらも存在している場合に
	// 柔軟に生成、データの読み込みを行うことができる
	auto& factory_ = Factory::GetInstance();
	std::unordered_map<std::string, std::shared_ptr<Component::UniqueComponentBase>, CommonStruct::StringHash, std::equal_to<>> componentCache_;

	m_prefabName   = PrefabName;
	m_categoryType = PrefabJsonData.value("CategoryType", 0u);

	// プレハブデータの読み込み
	if (JsonUtility::CheckIsContainAndArray(PrefabJsonData , "Components"))
	{
		for (const auto& componentData_ : PrefabJsonData["Components"])
		{
			// コンポーネントの名前を取得
			const std::string typeName_ = componentData_.value("TypeName" , CommonConstant::STRING_UNKNOWN);

			// 存在したらコンポーネントを生成
			auto component_ = factory_.CreateComponent(typeName_);

			if (component_)
			{
				component_->Init();
				component_->SetOwner(shared_from_this());
				// コンポーネント内で"typeid"をつかってクラス名を初期化してもよかったが
				// 処理効率が落ちる、二度手間なのでしなかった
				component_->SetTypeName(typeName_);

				if(componentData_.contains("PrefabData"))
				{
					component_->DeserializePrefabData(componentData_["PrefabData"]);
				}
				
				componentCache_.try_emplace(typeName_ , component_);
			}
		}
	}

	// スポーンデータの読み込み
	if (JsonUtility::CheckIsContainAndArray(SpawnJsonData, "Components"))
	{
		for (const auto& componentData_ : SpawnJsonData["Components"])
		{
			// コンポーネントの名前を取得
			const std::string typeName_ = componentData_.value("TypeName", CommonConstant::STRING_UNKNOWN);

			// "SpawnData"をデシリアライズ化
			auto itr_ = componentCache_.find(typeName_);
			if (itr_ != componentCache_.end())
			{
				if(itr_->second && componentData_.contains("SpawnData"))
				{
					itr_->second->DeserializeSpawnData(componentData_["SpawnData"]);
				}
			}
			else
			{
				// もしプレハブにないコンポーネントだった場合コンポーネントを生清
				auto component_ = factory_.CreateComponent(typeName_);

				if (component_)
				{
					component_->Init();
					component_->SetOwner(shared_from_this());
					// コンポーネント内で"typeid"をつかってクラス名を初期化してもよかったが
					// 処理効率が落ちる、二度手間なのでしなかった
					component_->SetTypeName(typeName_);

					if (componentData_.contains("SpawnData"))
					{
						component_->DeserializeSpawnData(componentData_["SpawnData"]);
					}

					componentCache_.try_emplace(typeName_, component_);
				}
			}
		}
	}

	// "SpawnData"、"PrefabData"のデシリアライズ化が完了したらコンポーネントをこのゲームオブジェクトにアタッチ
	for (const auto& [key_ , value_] : componentCache_)
	{
		AddComponent(value_);
	}
}

nlohmann::json GameObject::SerializeSpawnData()
{
	auto rootJson_ = nlohmann::json();

	// ゲームオブジェクトの名前を保存
	rootJson_["PrefabName"  ] = m_prefabName;
	rootJson_["CategoryType"] = m_categoryType;

	// "json::array"は保存順序が保証される
	auto componentArrayJson_ = nlohmann::json::array();

	for (const auto& [key_ , value_] : m_componentList)
	{
		nlohmann::json componentJson_ = nlohmann::json();
		nlohmann::json spawnDataJson_ = nlohmann::json();

		componentJson_["TypeName"] = value_->GetTypeName();

		spawnDataJson_ = value_->SerializeSpawnData();

		if (!spawnDataJson_.is_null())
		{
			componentJson_["SpawnData"] = spawnDataJson_;
		}

		componentArrayJson_.emplace_back(componentJson_);
	}

	rootJson_["Components"] = componentArrayJson_;

	return rootJson_;
}
nlohmann::json GameObject::SerializePrefabData()
{
	auto rootJson_ = nlohmann::json();

	// ゲームオブジェクトの名前を保存
	rootJson_["PrefabName"  ] = m_prefabName;
	rootJson_["CategoryType"] = m_categoryType;

	// "json::array"は保存順序が保証される
	auto componentArrayJson_ = nlohmann::json::array();

	for (const auto& [key_ , value_] : m_componentList)
	{
		nlohmann::json componentJson_  = nlohmann::json();
		nlohmann::json prefabDataJson_ = nlohmann::json();

		componentJson_["TypeName"] = value_->GetTypeName();

		prefabDataJson_ = value_->SerializePrefabData();

		if (!prefabDataJson_.is_null())
		{
			componentJson_["PrefabData"] = prefabDataJson_;
		}

		componentArrayJson_.emplace_back(componentJson_);
	}

	rootJson_["Components"] = componentArrayJson_;

	return rootJson_;
}

void GameObject::DeleteRequestedComponent()
{
	// 削除申請のあるコンポーネントを削除
	{
		auto itr_ = m_componentList.begin();

		while (itr_ != m_componentList.end())
		{
			if (itr_->second)
			{
				if (itr_->second->GetIsDeleteRequested())
				{
					itr_ = m_componentList.erase(itr_);
				}
				else
				{
					itr_++;
				}
			}
			else
			{
				itr_++;
			}
		}
	}

	// コンポーネントの"std::shared_ptr"が消えていたら削除
	{
		auto itr_ = m_baseComponentList.begin();

		while (itr_ != m_baseComponentList.end())
		{
			if (auto component_ = itr_->second.lock())
			{
				itr_++;
			}
			else
			{
				itr_ = m_baseComponentList.erase(itr_);
			}
		}
	}
}

void GameObject::AttachComponent(const std::string& WantAttachComponent)
{
	const auto& factory_ = Factory::GetInstance();
	
	auto component_ = factory_.CreateComponent(WantAttachComponent);
	
	// 登録されていないコンポーネントだったら追加しない
	if (!component_) { return; }

	component_->Init();
	component_->SetOwner(shared_from_this());
	// コンポーネント内で"typeid"をつかってクラス名を初期化してもよかったが
	// 処理効率が落ちる、二度手間なのでしなかった
	component_->SetTypeName(WantAttachComponent);

	AddComponent(component_);
}

void GameObject::AddComponent(std::shared_ptr<Component::UniqueComponentBase> WantAdd)
{
	const uint32_t id_     = WantAdd->GetTypeID    ();
	const uint32_t baseID_ = WantAdd->GetBaseTypeID();
	
	// 同じ中間基底クラスを継承しているコンポーネントの作製を禁止、中間基底クラスはあくまで"OCP"を実現するために作ったものだから
	// 何個もその中間基底クラスを継承したコンポーネントはいらない
	if (m_baseComponentList.contains(baseID_))
	{
		if (WantAdd->GetBaseTypeID() == baseID_) { return; }
	}

	m_baseComponentList.try_emplace(baseID_ , WantAdd);
	m_componentList.try_emplace    (id_     , WantAdd);
}