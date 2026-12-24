/*
 * FileName:     SlimeInternals.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/24
 *
 * スライムの内部データ
 */

#pragma once

namespace Components
{
	class Transform;
}
namespace GameObjects
{
	class GameObject;
}
namespace Colliders
{
	class BoxCollider;
	class SphereCollider;
}
namespace Renderings
{
	class ICameraScreen;
	class ParticleManager;
}
class SlimeModel;

// スライムの内部データ
struct SlimeInternals
{

	/* メンバ関数 */

	// コンストラクタ
	SlimeInternals(Ref<GameObject> owner);


	/* 初期値 */

	// 待機時間の最小
	float IdleTimeMin;
	// 待機時間の最大
	float IdleTimeMax;

	// 移動時間の最小
	float MoveTimeMin;
	// 移動時間の最大
	float MoveTimeMax;
	// 移動先領域の半径
	float MoveAreaRadius;
	// 移動速度
	float MoveVelocity;
	// 移動パーティクルの間隔
	float MoveParticleInterval;

	// カメラ画面のインタフェースの参照
	Ref<const Renderings::ICameraScreen> ICameraScreenRef;


	/* メンバ変数 */

	// 初期位置
	Math::Vector3 basePosition;

	// 回転
	Spring<Math::Quaternion> rotation;

	// モデルの参照
	Ref<SlimeModel> modelRef;
	// パーティクル管理の参照
	Ref<Renderings::ParticleManager> particleManagerRef;

	// トランスフォームの参照
	Ref<Transform> transformRef;
	// 長方形の当たり判定の参照
	Ref<Colliders::BoxCollider> boxColliderRef;
	// 球の当たり判定の参照
	Ref<Colliders::SphereCollider> sphereColliderRef;

};
