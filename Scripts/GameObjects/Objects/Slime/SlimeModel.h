/*
 * FileName:     SlimeModel.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/24
 *
 * スライムのモデル
 */

#pragma once

#include "Scripts/Commons/Components/Component.h"

namespace Components
{
	class Transform;
}
namespace Renderings
{
	class ICameraScreen;
}
class Slime;

// スライムのモデル
class SlimeModel : public Component
{

public:


	/* メンバ関数 */

	// コンストラクタ
	SlimeModel(const ComponentDesc& desc);

	// 初期値を設定
	void SetSerializeField(const nlohmann::ordered_json& json, Ref<IGameObjectFinder> iGameObjectFinder) override;
	// 初期化処理
	void Initalize(Ref<IGameObjectFinder> iGameObjectFinder) override;

	// 更新処理
	void Update(float elapsedTime, Ref<const Slime> slimeRef);

	// 移動
	void Translate(float elapsedTime, Ref<const Slime> slimeRef);
	// 回転
	void Rotate(float elapsedTime, Ref<const Slime> slimeRef);
	// スケーリング
	void Scaling(float elapsedTime, Ref<const Slime> slimeRef);

	// 映るカメラ画面の参照を追加
	void AddICameraScreenRef(Ref<const Renderings::ICameraScreen> iCameraScreenRef);

	// トランスフォームを設定
	void SetTransform(Ref<const Transform> transformRef);


private:


	/* 初期値 */

	// 呼吸周期
	float BreathingCycle;
	// 呼吸の強さ
	float BreathingIntensity;


	/* メンバ変数 */

	// 呼吸周期
	Cycled m_breathingCycle;
	// 呼吸の強さ
	Spring<float> m_breathingIntensity;

	// 自身のトランスフォームの参照
	Ref<Transform> m_transformRef;

};
