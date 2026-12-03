/*
 * FileName:     Coin.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/03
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

	// カメラ画面の参照を追加
	void AddICameraScreenRef(Ref<const Renderings::ICameraScreen> iCameraScreenRef);

	// 優先順位を取得
	int GetOrder() const { return m_order; }

	// 当たり判定の取得
	const Math::Box& GetBox() const;

private:


	/* メンバ関数 */

	// 回転速度
	float m_rotateSpeed;
	// 優先順位
	int m_order;

	// トランスフォームの参照
	Ref<Transform> m_transformRef;
	// 長方形の当たり判定の参照
	Ref<Colliders::BoxCollider> m_boxColliderRef;

};
