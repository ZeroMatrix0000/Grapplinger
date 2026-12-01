/*
 * FileName:     ShadowManager.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/01
 *
 * 影情報管理
 */

#pragma once

#include "Shadow.h"
#include "Scripts/Commons/Components/Component.h"

namespace Components
{
	class Transform;
}
namespace Renderings
{
	class ConstantBuffer;
}

// ターゲット照準
class ShadowManager : public Component
{

public:


	/* メンバ関数 */

	// コンストラクタ
	ShadowManager(const ComponentDesc& desc);

	// 初期値を設定
	void SetSerializeField(const nlohmann::ordered_json& json, Ref<IGameObjectFinder> iGameObjectFinder) override;
	// 初期化処理
	void Initalize(Ref<IGameObjectFinder> iGameObjectFinder) override;

	// 定数バッファを更新
	void UpdateConstantBuffer(Ref<Renderings::ConstantBuffer> constantBufferRef) const;

	// メッセージを受け取る
	void AcceptMessage(const std::string& message, const std::any& value) override;


private:


	/* メンバ関数 */

	// 影情報を削除
	void DeleteTarget(Ref<Transform> transformRef);


	/* メンバ変数 */

	// 影情報リスト
	std::vector<Shadow> m_shadows;

};
