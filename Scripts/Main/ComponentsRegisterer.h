/*
 * FileName:     ComponentsRegisterer.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/15
 *
 * コンポーネント登録者
 */

#pragma once

namespace Components
{
	class ComponentManager;
}
namespace GameObjects
{
	class GameObjectManager;
}
namespace Renderings
{
	class IModel3DRenderer;
	class IImageRenderer;
	class ITextRenderer;
	class ITextMeshRenderer;
	class IColliderRenderer;
}
namespace Systems
{
	class IResources;
	class IFlagManager;
}
class GameContext;

// コンポーネント登録者
namespace ComponentsRegisterer
{
	// コンポーネント登録
	void RegisterComponents
	(
		Ref<ComponentManager>              componentManager,
		Ref<GameObjectManager>             gameObjectManager,
		Ref<Renderings::IModel3DRenderer>  iModelRenderer,
		Ref<Renderings::IImageRenderer>    iimageRenderer,
		Ref<Renderings::ITextRenderer>     iTextRenderer,
		Ref<Renderings::ITextMeshRenderer> iTextMeshRenderer,
		Ref<Renderings::IColliderRenderer> iColliderRenderer,
		Ref<Systems::IResources>           iResources,
		Ref<Systems::IFlagManager>         iFlagManager,
		Ref<const GameContext>             context
	);
}
