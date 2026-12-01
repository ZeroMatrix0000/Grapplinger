/*
 * FileName:     Coin.h
 * Author:       Takao Hayata
 * Last Updated: 2026/11/30
 *
 * コイン
 */

#pragma once

#include "Scripts/Commons/Components/Component.h"

namespace Components
{
	class Transform;
}
namespace Colliders
{
	class BoxCollider;
}
namespace Renderings
{
	class ICameraScreen;
}

// コイン
class Coin : public Component
{

public:


	/* メンバ関数 */

	// コンストラクタ
	Coin(const ComponentDesc& desc);

	// 初期値を設定
	void SetSerializeField(const nlohmann::ordered_json& json, Ref<IGameObjectFinder> iGameObjectFinder) override;
	// 初期化処理
	void Initalize(Ref<IGameObjectFinder> iGameObjectFinder) override;

	// 更新処理
	void Update(float elapsedTime);


private:


	/* メンバ関数 */

	// トランスフォームの参照
	Ref<Transform> m_transformRef;
	// 長方形の当たり判定の参照
	Ref<Colliders::BoxCollider> m_boxColliderRef;

	// カメラ画面のインタフェースの参照
	Ref<const Renderings::ICameraScreen> m_iCameraScreenRef;

};
