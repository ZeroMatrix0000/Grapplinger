/*
 * FileName:     CoinManager.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/01
 *
 * コイン管理
 */

#pragma once

#include "Scripts/Commons/Components/Component.h"

namespace Renderings
{
	class ICameraScreen;
}
class Coin;

// コイン管理
class CoinManager : public Component
{

public:


	/* メンバ関数 */

	// コンストラクタ
	CoinManager(const ComponentDesc& desc);

	// 初期値を設定
	void SetSerializeField(const nlohmann::ordered_json& json, Ref<IGameObjectFinder> iGameObjectFinder) override;
	// 初期化処理
	void Initalize(Ref<IGameObjectFinder> iGameObjectFinder) override;

	// 更新処理
	void Update(float elapsedTime);

	// メッセージを受け取る
	void AcceptMessage(const std::string& message, const std::any& value) override;


private:


	/* メンバ関数 */

	// カメラ画面のインタフェースの参照
	Ref<const Renderings::ICameraScreen> m_iCameraScreenRef;

	// チェックポイントの参照リスト
	std::vector<Ref<Coin>> m_coinRefs;

};
