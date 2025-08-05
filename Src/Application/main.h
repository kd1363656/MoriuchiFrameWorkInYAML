#pragma once
#include "Application/Utility/Common/CommonStruct.h"

//============================================================
// アプリケーションクラス
//	APP.～ でどこからでもアクセス可能
//============================================================
class Application
{
// メンバ
public:

	// アプリケーション実行
	void Execute();

	// アプリケーション終了
	void End()							{ m_endFlag = true; }

	const KdWindow& GetWindow() const { return m_window; }

	const CommonStruct::WindowSize& GetWindowSize() const { return m_windowSize; }

	HWND GetWindowHandle()		const	{ return m_window.GetWndHandle();     }
	int  GetMouseWheelValue()	const	{ return m_window.GetMouseWheelVal(); }

	int GetNowFPS()				const	{ return m_fpsController.GetNowFps(); }
	int GetMaxFPS()				const	{ return m_fpsController.GetMaxFps(); }

private:

	void KdBeginUpdate();
	void PreUpdate();
	void Update();
	void PostUpdate();
	void KdPostUpdate();

	void KdBeginDraw(bool usePostProcess = true);
	void PreDraw();
	void Draw();
	void PostDraw();
	void DrawSprite();
	void KdPostDraw();

	// アプリケーション初期化
	bool Init(int w, int h);

	// アプリケーション解放
	void Release();

	// ゲームウィンドウクラス
	KdWindow		m_window;

	// FPSコントローラー
	KdFPSController	m_fpsController;

	CommonStruct::WindowSize m_windowSize = {};

	// ゲーム終了フラグ trueで終了する
	bool		m_endFlag = false;

//=====================================================
// シングルトンパターン
//=====================================================
private:
	// 
	Application() {}

public:
	static Application &Instance(){
		static Application Instance;
		return Instance;
	}
};
