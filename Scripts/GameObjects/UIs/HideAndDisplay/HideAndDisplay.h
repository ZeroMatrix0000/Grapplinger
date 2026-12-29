/*
 * FileName:     HideAndDisplay.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/29
 *
 * 表示非表示
 */

#pragma once

#include "Scripts/Commons/Components/Component.h"

namespace Components
{
	class RectTransform;
}
namespace Renderings
{
	class Image;
	class TextMesh;
}

// 画面端UI
class HideAndDisplay : public Component
{

public:


	/* メンバ関数 */

	// コンストラクタ
	HideAndDisplay(const ComponentDesc& desc);

	// 初期値を設定
	void SetSerializeField(const nlohmann::ordered_json& json, Ref<IGameObjectFinder> iGameObjectFinder) override;
	// 初期化処理
	void Initalize(Ref<IGameObjectFinder> iGameObjectFinder) override;

	// 更新処理
	void Update(float elapsedTime, bool isDisplay);


private:


	/* 初期値 */

	// 移動にかける時間
	float MoveTime;

	// 表示位置
	Math::Vector2 DisplayPosition;
	// 隠れる位置
	Math::Vector2 HidePosition;


	/* メンバ変数 */

	// 表示しているか
	bool m_isDisplay;

	// 表示位置
	Easing::Value<Math::Vector2> m_position;
	// 不透明度
	Easing::Value<float> m_alpha;

	// トランスフォームの参照
	Ref<RectTransform> m_transformRef;
	// テキストのポインタ
	Renderings::TextMesh* m_textMeshPtr;

};
