#pragma once

class GameObject;

class ResourceController;

class GameObjectFileSaveAndLoad;
class PrefabFileSaveAndLoad;

class BaseScene
{

public:

	BaseScene         () = default;
	virtual ~BaseScene() = default;

	virtual void Init();

	void PreUpdate ();
	void Update    ();
	void PostUpdate();

	void PreDraw   ();
	void Draw      ();
	void DrawSprite();
	void DrawDebug ();

	// オブジェクトリストを取得
	const std::list<std::shared_ptr<GameObject>>& GetGameObjectList() const
	{
		return m_gameObjectList;
	}
	
	// オブジェクトリストに追加
	void AddGameObject(const std::shared_ptr<GameObject> AddGameObject)
	{
		m_gameObjectList.emplace_back(AddGameObject);
	}

	std::weak_ptr<ResourceController> GetResourceController() const { return m_resourceController; }

	std::weak_ptr<GameObjectFileSaveAndLoad> GetGameObjectFileSaveAndLoad() { return m_gameObjectFileSaveAndLoad; }
	std::weak_ptr<PrefabFileSaveAndLoad>     GetPrefabFileSaveAndLoad    () { return  m_prefabFileSaveAndLoad;    }

protected:

	virtual const std::string_view GetPrefabSaveAndLoadListFilePath() const = 0;
	virtual const std::string_view GetGameObjectSaveAndLoadFilePath() const = 0;

	// 継承先シーンで必要ならオーバーライドする
	virtual void Event();
	
	// 全オブジェクトのアドレスをリストで管理
	std::list<std::shared_ptr<class GameObject>> m_gameObjectList;

	std::shared_ptr<ResourceController> m_resourceController = nullptr;

	std::shared_ptr<GameObjectFileSaveAndLoad> m_gameObjectFileSaveAndLoad = nullptr;
	std::shared_ptr<PrefabFileSaveAndLoad>     m_prefabFileSaveAndLoad     = nullptr;
};
