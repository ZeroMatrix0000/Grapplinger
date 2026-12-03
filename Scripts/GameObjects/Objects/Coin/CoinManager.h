/*
 * FileName:     CoinManager.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/03
 *
 * コイン管理
 */

#pragma once

#include "Scripts/Commons/Components/Component.h"

namespace Components
{
	class Transform;
}
namespace Renderings
{
	class ParticleManager;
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

	// プレイヤーとの当たり判定
	void PlayerCollide(const Math::Box& player, const std::optional<Math::Line>& wire);

	// メッセージを受け取る
	void AcceptMessage(const std::string& message, const std::any& value) override;


private:


	/* メンバ関数 */

	// チェックポイントの参照リスト
	std::vector<Ref<Coin>> m_coinRefs;

	// カメラ画面のインタフェースの参照
	Ref<const Renderings::ICameraScreen> m_iCameraScreenRef;

	// トランスフォームの参照
	Ref<Transform> m_transformRef;
	// パーティクル管理の参照
	Ref<Renderings::ParticleManager> m_particleManagerRef;

};
