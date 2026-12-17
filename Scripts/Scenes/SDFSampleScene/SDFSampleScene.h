/*
 * FileName:     SDFSampleScene.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/17
 *
 * SDFサンプルシーン
 */

#pragma once

#include "Scripts/Commons/Scenes/Scene.h"

namespace Renderings
{
	class Canvas;
}
class GameContext;

// SDFサンプルシーン
class SDFSampleScene : public Scenes::Scene<GameContext>
{

	typedef Scene<GameContext> Scene;


public:


	/* メンバ関数 */

	// コンストラクタ
	SDFSampleScene(const ComponentDesc& desc, Ref<const GameContext> context);

	// 初期化処理
	void Initialize() override;
	// 更新処理
	void Update(float elapsedTime) override;
	// 終了処理
	void Finalize() override;

	// メッセージを受け取る
	void AcceptMessage(const std::string& message, const std::any& value) override;


private:


	/* メンバ変数 */

	// キャンバスの参照
	Ref<Renderings::Canvas> m_canvasRef;

};
