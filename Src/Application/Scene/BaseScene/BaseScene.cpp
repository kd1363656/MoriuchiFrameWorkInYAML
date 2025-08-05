#include "BaseScene.h"

#include "../../GameObject/GameObject.h"

#include "../../Component/Render/RenderUniqueComponentBase.h"
#include "../../Component/Render/Shader/ShaderTypeUniqueComponent.h"
#include "../../Component/Camera/CameraUniqueComponent.h"
#include "../../Component/Collider/DebugWire/CollisionDebugWireUniqueComponent.h"

#include "../../Resource/ResourceController.h"

#include "../../Utility/Common/CommonEnum.h"
#include "../../Utility/Common/CommonConstant.h"

#include "../../FileSaveAndLoad/GameObject/GameObjectFileSaveAndLoad.h"
#include "../../FileSaveAndLoad/Prefab/PrefabFileSaveAndLoad.h"

#include "../../../System/ImGui/ImGuiManager.h"
#include "../../../System/ImGui/Config/SceneView/SceneViewImGuiConfig.h"

void BaseScene::PreUpdate()
{
	auto itr_ = m_gameObjectList.begin();

	// 削除依頼のあるゲームオブジェクトを削除
	// 初めて"erase_if"を使っているので処理の不備が起きたら注意
	std::erase_if(m_gameObjectList, [](const auto& Pair) -> bool
	{
		return Pair->GetIsDeleteRequested();
	});

	for (const auto& gameObject_ : m_gameObjectList)
	{
		gameObject_->PreUpdate();
	}
}

void BaseScene::Update()
{
	// シーン毎のイベント処理
	Event();

	// KdGameObjectを継承した全てのオブジェクトの更新 (ポリモーフィズム)
	for (const auto& gameObject_ : m_gameObjectList)
	{
		gameObject_->Update();
	}
}

void BaseScene::PostUpdate()
{
	for (const auto& gameObject_ : m_gameObjectList)
	{
		gameObject_->PostUpdate();
	}
}

// カメラを描画するために必要
void BaseScene::PreDraw()
{
	const auto  sceneViewImGuiConfig_ = ImGuiManager::GetInstance().GetImGuiConfig<SceneViewImGuiConfig>().lock();
	const bool  canShowDebugWindowFlag_    = KdDebugGUI::Instance().GetCanShowDebugWindowFlag                       ();
	
	if(sceneViewImGuiConfig_ && canShowDebugWindowFlag_)
	{
		// 前バックバッファの情報をクリア
		sceneViewImGuiConfig_->GetRenderTargetPack().ClearTexture();
		// デバック用のシーンビューに今のバックバッファに描画されているものを描画
		sceneViewImGuiConfig_->GetRenderTargetChanger().ChangeRenderTarget(sceneViewImGuiConfig_->GetRenderTargetPack());
	}

	// TODO
	for (const auto& obj_ : m_gameObjectList)
	{
		if(auto camera_ = obj_->GetBaseComponent<CameraUniqueComponent>().lock())
		{
			camera_->PreDraw();
		}
	}

	// 描画をこのバックバッファに戻す
	if (sceneViewImGuiConfig_ && canShowDebugWindowFlag_)
	{
		sceneViewImGuiConfig_->GetRenderTargetChanger().UndoRenderTarget();
	}
}

void BaseScene::Draw()
{
	const auto  sceneViewImGuiConfig_ = ImGuiManager::GetInstance().GetImGuiConfig<SceneViewImGuiConfig>().lock();
	const bool  canShowDebugWindowFlag_ = KdDebugGUI::Instance().GetCanShowDebugWindowFlag();

	// 前情報のバッファはクリアしないなぜならこの関数より前に呼び出されるのが"PreDraw"関数だから
	if (sceneViewImGuiConfig_ && canShowDebugWindowFlag_)
	{
		// デバック用のシーンビューに今のバックバッファに描画されているものを描画
		sceneViewImGuiConfig_->GetRenderTargetChanger().ChangeRenderTarget(sceneViewImGuiConfig_->GetRenderTargetPack());
	}

	// ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== =====
	// 光を遮るオブジェクト(不透明な物体や2Dキャラ)はBeginとEndの間にまとめてDrawする
	KdShaderManager::Instance().m_StandardShader.BeginGenerateDepthMapFromLight();
	{
		for (const auto& obj_ : m_gameObjectList)
		{
			if(auto render_ = obj_->GetBaseComponent<RenderUniqueComponentBase>().lock())
			{
				render_->Draw(CommonEnum::ShaderBaseType::GenerateDepthMapFromLight);
			}
		}
	}
	KdShaderManager::Instance().m_StandardShader.EndGenerateDepthMapFromLight();

	// ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== =====
	// 陰影のないオブジェクト(背景など)はBeginとEndの間にまとめてDrawする
	KdShaderManager::Instance().m_StandardShader.BeginUnLit();
	{
		for (const auto& obj_ : m_gameObjectList)
		{
			if (auto render_ = obj_->GetBaseComponent<RenderUniqueComponentBase>().lock())
			{
				render_->Draw(CommonEnum::ShaderBaseType::UnLit);
			}
		}
	}
	KdShaderManager::Instance().m_StandardShader.EndUnLit();

	// ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== =====
	// 陰影のあるオブジェクト(不透明な物体や2Dキャラ)はBeginとEndの間にまとめてDrawする
	KdShaderManager::Instance().m_StandardShader.BeginLit();
	{
		for (const auto& obj_ : m_gameObjectList)
		{
			if (auto render_ = obj_->GetBaseComponent<RenderUniqueComponentBase>().lock())
			{
				render_->Draw(CommonEnum::ShaderBaseType::Lit);
			}
		}
	}
	KdShaderManager::Instance().m_StandardShader.EndLit();

	// ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== =====
	// 陰影のないオブジェクト(エフェクトなど)はBeginとEndの間にまとめてDrawする
	KdShaderManager::Instance().m_StandardShader.BeginUnLit();
	{
		for (const auto& obj_ : m_gameObjectList)
		{
			if (auto render_ = obj_->GetBaseComponent<RenderUniqueComponentBase>().lock())
			{
				render_->Draw(CommonEnum::ShaderBaseType::Effect);
			}
		}
	}
	KdShaderManager::Instance().m_StandardShader.EndUnLit();

	// ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== =====
	// 光源オブジェクト(自ら光るオブジェクトやエフェクト)はBeginとEndの間にまとめてDrawする
	KdShaderManager::Instance().m_postProcessShader.BeginBright();
	{
		for (const auto& obj_ : m_gameObjectList)
		{
			if (auto render_ = obj_->GetBaseComponent<RenderUniqueComponentBase>().lock())
			{
				render_->Draw(CommonEnum::ShaderBaseType::Bright);
			}
		}
	}
	KdShaderManager::Instance().m_postProcessShader.EndBright();

	// 描画をこのバックバッファに戻す
	if (sceneViewImGuiConfig_ && canShowDebugWindowFlag_)
	{
		sceneViewImGuiConfig_->GetRenderTargetChanger().UndoRenderTarget();
	}
}

void BaseScene::DrawSprite()
{
	const auto  sceneViewImGuiConfig_ = ImGuiManager::GetInstance().GetImGuiConfig<SceneViewImGuiConfig>().lock();
	const bool  canShowDebugWindowFlag_ = KdDebugGUI::Instance().GetCanShowDebugWindowFlag();

	if (sceneViewImGuiConfig_ && canShowDebugWindowFlag_)
	{
		// デバック用のシーンビューに今のバックバッファに描画されているものを描画
		sceneViewImGuiConfig_->GetRenderTargetChanger().ChangeRenderTarget(sceneViewImGuiConfig_->GetRenderTargetPack());
	}

	// ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== =====
	// 2Dの描画はこの間で行う
	KdShaderManager::Instance().m_spriteShader.Begin();
	{
		for (const auto& obj_ : m_gameObjectList)
		{
			if (auto render_ = obj_->GetBaseComponent<RenderUniqueComponentBase>().lock())
			{
				render_->Draw(CommonEnum::ShaderBaseType::Sprite);
			}
		}
	}
	KdShaderManager::Instance().m_spriteShader.End();

	// 描画をこのバックバッファに戻す
	if (sceneViewImGuiConfig_ && canShowDebugWindowFlag_)
	{
		sceneViewImGuiConfig_->GetRenderTargetChanger().UndoRenderTarget();
	}
}

void BaseScene::DrawDebug()
{
	const auto  sceneViewImGuiConfig_ = ImGuiManager::GetInstance().GetImGuiConfig<SceneViewImGuiConfig>().lock();
	const bool  canShowDebugWindowFlag_ = KdDebugGUI::Instance().GetCanShowDebugWindowFlag();

	// 前情報のバッファはクリアしないなぜならこの関数より前に呼び出されるのが"PreDraw"関数だから
	if (sceneViewImGuiConfig_ && canShowDebugWindowFlag_)
	{
		// デバック用のシーンビューに今のバックバッファに描画されているものを描画
		sceneViewImGuiConfig_->GetRenderTargetChanger().ChangeRenderTarget(sceneViewImGuiConfig_->GetRenderTargetPack());
	}

	// ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== ===== =====
	// デバッグ情報の描画はこの間で行う
	KdShaderManager::Instance().m_StandardShader.BeginUnLit();
	{
		for (const auto& obj : m_gameObjectList)
		{
			if (auto debugWier_ = obj->GetComponent<CollisionDebugWireUniqueComponent>().lock())
			{
				debugWier_->DrawDebug();
			}
		}
	}
	KdShaderManager::Instance().m_StandardShader.EndUnLit();

	// 描画をこのバックバッファに戻す
	if (sceneViewImGuiConfig_ && canShowDebugWindowFlag_)
	{
		sceneViewImGuiConfig_->GetRenderTargetChanger().UndoRenderTarget();
	}
}

void BaseScene::Event()
{
	// 各シーンで必要な内容を実装(オーバーライド)する
}

void BaseScene::Init()
{
	// リソース管理クラスの生成・初期化
	if (!m_resourceController)
	{
		m_resourceController = std::make_shared<ResourceController>();
		m_resourceController->Init();
	}

	// ゲームオブジェクトの出現所法、プレハブ情報を読み込む
	if (!m_prefabFileSaveAndLoad)
	{
		m_prefabFileSaveAndLoad = std::make_shared<PrefabFileSaveAndLoad>();
		m_prefabFileSaveAndLoad->Init();
		m_prefabFileSaveAndLoad->SetSaveAndLoadFilePath(GetPrefabSaveAndLoadListFilePath().data());
		m_prefabFileSaveAndLoad->LoadFile();
	}

	if(!m_gameObjectFileSaveAndLoad)
	{
		m_gameObjectFileSaveAndLoad = std::make_shared<GameObjectFileSaveAndLoad>();
		m_gameObjectFileSaveAndLoad->Init();
		m_gameObjectFileSaveAndLoad->SetSaveAndLoadFilePath(GetGameObjectSaveAndLoadFilePath().data());
		m_gameObjectFileSaveAndLoad->LoadFile();
	}

	// すべての必要なコンポーネントを読み込み終わったらコンポーネント同士の連携を行なったり
	// 必要なリソースのファイルパスをもとに初期化を行う
	for (const auto& gameObject_ : m_gameObjectList)
	{
		gameObject_->PostLoadInit();
	}

	// すべてロードし終わってからフライウェイトで管理していたオブジェクトを削除
	// そうすることで前回のシーンで使用したリソースのインスタンスを渡すことができるのでロード時間を短縮できる
	if(m_resourceController)
	{
		m_resourceController->ClearCachedAssets();
	}
}