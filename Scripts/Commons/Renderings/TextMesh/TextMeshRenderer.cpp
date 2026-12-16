/*
 * FileName:     TextMeshRenderer.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/15
 *
 * テキストメッシュ描画
 */

#include "Pch.h"
#include "TextMeshRenderer.h"

#include "TextMesh.h"

// コンストラクタ
Renderings::TextMeshRenderer::TextMeshRenderer()
	: m_textMeshRefs{}
{
}

// テキストメッシュの参照を追加
void Renderings::TextMeshRenderer::AddTextMeshRef(Ref<const TextMesh> textMeshRef)
{
	m_textMeshRefs.push_back(textMeshRef);
}

// テキストメッシュの参照を削除
void Renderings::TextMeshRenderer::RemoveTextMeshRef(Ref<const TextMesh> textMeshRef)
{
	auto it = std::ranges::find(m_textMeshRefs, textMeshRef);
	if (it != m_textMeshRefs.end())
	{
		m_textMeshRefs.erase(it);
	}
}

// テキストメッシュの参照リストをソート
void Renderings::TextMeshRenderer::SortTextMeshRefs()
{
	// レイヤー順にソート
	std::ranges::sort(m_textMeshRefs, [](Ref<const TextMesh> ref1, Ref<const TextMesh> ref2) {return ref1->GetOrderInLayer() < ref2->GetOrderInLayer(); });
}
