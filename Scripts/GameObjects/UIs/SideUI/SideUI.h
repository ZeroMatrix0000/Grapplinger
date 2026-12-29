/*
 * FileName:     SideUI.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/29
 *
 * 画面端UI
 */

#pragma once

#include "Scripts/Commons/Components/Component.h"

class HideAndDisplay;

// 画面端UI
class SideUI : public Component
{

public:


	/* メンバ関数 */

	// コンストラクタ
	SideUI(const ComponentDesc& desc);

	// 初期値を設定
	void SetSerializeField(const nlohmann::ordered_json& json, Ref<IGameObjectFinder> iGameObjectFinder) override;
	// 初期化処理
	void Initalize(Ref<IGameObjectFinder> iGameObjectFinder) override;

	// 更新処理
	void Update(float elapsedTime, bool isHide);


private:


	/* 初期値 */

	// 隠れるまでの時間
	float HideTime;


	/* メンバ変数 */

	// 表示タイマー
	Limited m_displayTimer;

	// 表示非表示の参照
	Ref<HideAndDisplay> m_hideAndDisplay;

};
