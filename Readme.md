```mermaid

classDiagram

class BoxCollider <<Colliders>>
class SphereCollider <<Colliders>>
class MeshCollider <<Colliders>>
class Component <<Components>>
class ComponentCreatePermit <<Components>>
class ComponentDesc <<Components>>
class ComponentManager <<Components>>
class IComponentManager <<Components>>
class Observer <<Components>>
class RectTransform <<Components>>
class Transform <<Components>>
class GameObject <<GameObjects>>
class GameObjectManager <<GameObjects>>
class IGameObjectFinder <<GameObjects>>
class IGameObjectInstantiator <<GameObjects>>
class IGameObjectManager <<GameObjects>>
class IImageRenderer <<Renderings_Image>>
class Image <<Renderings_Image>>
class ImageRenderer <<Renderings_Image>>
class ImageSource <<Renderings_Image>>
class IModel3DRenderer <<Renderings_Model3D>>
class InstancingEffectFactory <<Renderings_Model3D>>
class Model3D <<Renderings_Model3D>>
class Model3DRenderer <<Renderings_Model3D>>
class Model3DSource <<Renderings_Model3D>>
class Particle <<Renderings_Particle>>
class ParticleManager <<Renderings_Particle>>
class ParticleSample <<Renderings_Particle>>
class ConstantBuffer <<Renderings_Shader>>
class PixelShader <<Renderings_Shader>>
class VertexShader <<Renderings_Shader>>
class DecorationString <<Renderings_Text_Legacy>>
class DecorationTextRenderer <<Renderings_Text_Legacy>>
class ITextRenderer <<Renderings_Text_Legacy>>
class Text <<Renderings_Text_Legacy>>
class TextColorEffect <<Renderings_Text_Legacy>>
class TextOutlineRenderer <<Renderings_Text_Legacy>>
class TextRenderer <<Renderings_Text_Legacy>>
class TextRendererHelper <<Renderings_Text_Legacy>>
class Font <<Renderings_TextMesh>>
class ITextMeshRenderer <<Renderings_TextMesh>>
class TaggedString <<Renderings_TextMesh>>
class TextMesh <<Renderings_TextMesh>>
class TextMeshRenderer <<Renderings_TextMesh>>
class TextMeshRendererHelper <<Renderings_TextMesh>>
class CameraScreen <<Renderings>>
class Canvas <<Renderings>>
class ColliderRenderer <<Renderings>>
class DeviceResources <<Renderings>>
class DeviceResources2D <<Renderings>>
class ICameraScreen <<Renderings>>
class IColliderRenderer <<Renderings>>
class Renderer <<Renderings>>
class RenderingResources <<Renderings>>
class ISceneManager <<Scenes>>
class Scene <<Scenes>>
class SceneManager <<Scenes>>
class SceneTransitionAnimation <<Scenes>>
class ErrorMessage <<Systems>>
class FlagManager <<Systems>>
class IErrorMessage <<Systems>>
class IFlagManager <<Systems>>
class IInput <<Systems>>
class Input <<Systems>>
class IResources <<Systems>>
class ITimer <<Systems>>
class IWindowController <<Systems>>
class JsonSerializer <<Systems>>
class OnlyOne <<Systems>>
class Resources <<Systems>>
class State <<Systems>>
class Timer <<Systems>>
class WindowController <<Systems>>

BoxCollider --|> Component
BoxCollider o-- Transform
BoxCollider "1" o-- "*" ICameraScreen
BoxCollider o-- IColliderRenderer
MeshCollider --|> Component
MeshCollider o-- Transform
MeshCollider "1" o-- "*" ICameraScreen
MeshCollider o-- IColliderRenderer
MeshCollider o-- IResources
SphereCollider --|> Component
SphereCollider o-- Transform
SphereCollider "1" o-- "*" ICameraScreen
SphereCollider o-- IColliderRenderer

Component --|> Observer
Component o-- GameObject
Component o-- IGameObjectInstantiator
Component ..> ComponentDesc
Component ..> IGameObjectFinder
ComponentCreatePermit --|> OnlyOne
ComponentDesc o-- GameObject
ComponentDesc o-- IGameObjectInstantiator
ComponentDesc ..> ComponentCreatePermit
ComponentManager --|> IComponentManager
ComponentManager *-- ComponentCreatePermit
ComponentManager "1" o-- "*" Component
ComponentManager o-- IGameObjectInstantiator
ComponentManager ..> ComponentDesc
IComponentManager --|> OnlyOne
IComponentManager ..> Component
IComponentManager ..> GameObject
RectTransform --|> Component
Transform --|> Component

GameObject "1" *-- "*" Component
GameObject o-- IComponentManager
GameObject ..> IGameObjectFinder
GameObjectManager --|> IGameObjectManager
GameObjectManager "1" *-- "*" GameObject
GameObjectManager o-- IComponentManager
GameObjectManager o-- IResources
GameObjectManager ..> Component
IGameObjectFinder --|> OnlyOne
IGameObjectFinder ..> GameObject
IGameObjectInstantiator --|> OnlyOne
IGameObjectInstantiator ..> GameObject
IGameObjectManager --|> IGameObjectFinder
IGameObjectManager --|> IGameObjectInstantiator

IImageRenderer --|> OnlyOne
IImageRenderer ..> Image
Image --|> Component
Image o-- ImageSource
Image o-- PixelShader
Image o-- RectTransform
Image o-- Canvas
Image o-- IImageRenderer
Image o-- IResources
ImageRenderer --|> IImageRenderer
ImageRenderer "1" o-- "*" Image
ImageRenderer o-- PixelShader

IModel3DRenderer --|> OnlyOne
IModel3DRenderer ..> ICameraScreen
InstancingEffectFactory o-- Model3DSource
Model3D --|> Component
Model3D o-- Transform
Model3D o-- Model3DSource
Model3D "1" o-- "*" ICameraScreen
Model3D o-- IResources
Model3DRenderer --|> IModel3DRenderer
Model3DRenderer "1" o-- "*" ICameraScreen
Model3DRenderer o-- PixelShader
Model3DRenderer o-- VertexShader
Model3DSource o-- PixelShader
Model3DSource o-- VertexShader
Model3DSource ..> InstancingEffectFactory

Particle "1" o-- "*" ICameraScreen
Particle o-- IResources
Particle ..> Transform
ParticleManager --|> Component
ParticleManager "1" *-- "*" Particle
ParticleManager o-- Transform
ParticleManager "1" o-- "*" ICameraScreen
ParticleManager o-- IResources
ParticleSample --|> Particle

PixelShader *-- ConstantBuffer
VertexShader *-- ConstantBuffer

DecorationString "1" *-- "*" TextColorEffect
ITextRenderer --|> OnlyOne
ITextRenderer ..> Text
Text --|> Component
Text *-- DecorationString
Text o-- RectTransform
Text o-- Canvas
Text o-- ITextRenderer
TextOutlineRenderer o-- Text
TextRenderer --|> ITextRenderer
TextRenderer *-- TextRendererHelper
TextRenderer *-- DecorationTextRenderer
TextRenderer "1" o-- "*" Text
TextRendererHelper o-- TextRenderer
TextRendererHelper ..> Text
TextRendererHelper ..> DecorationTextRenderer

ITextMeshRenderer --|> OnlyOne
ITextMeshRenderer ..> TextMesh
TextMesh --|> Component
TextMesh *-- TaggedString
TextMesh o-- Font
TextMesh o-- RectTransform
TextMesh o-- Canvas
TextMesh o-- ITextMeshRenderer
TextMesh o-- IResources
TextMeshRenderer --|> ITextMeshRenderer
TextMeshRenderer *-- TextMeshRendererHelper
TextMeshRenderer "1" o-- "*" TextMesh
TextMeshRenderer o-- PixelShader
TextMeshRendererHelper o-- TextMeshRenderer
TextMeshRendererHelper ..> TextMesh
TextMeshRendererHelper ..> Font

CameraScreen --|> ICameraScreen
Canvas --|> Component
ColliderRenderer --|> IColliderRenderer
ColliderRenderer "1" o-- "*" BoxCollider
ColliderRenderer "1" o-- "*" SphereCollider
ColliderRenderer "1" o-- "*" MeshCollider
DeviceResources --|> OnlyOne
DeviceResources2D --|> OnlyOne
DeviceResources2D o-- DeviceResources
ICameraScreen --|> Component
ICameraScreen o-- IModel3DRenderer
ICameraScreen "1" o-- "*" Model3DSource
ICameraScreen "1" o-- "*" Model3D
ICameraScreen "1" o-- "*" Particle
IColliderRenderer --|> OnlyOne
IColliderRenderer ..> BoxCollider
IColliderRenderer ..> SphereCollider
IColliderRenderer ..> MeshCollider
Renderer --|> OnlyOne
Renderer *-- Model3DRenderer
Renderer *-- ImageRenderer
Renderer *-- TextRenderer
Renderer *-- TextMeshRenderer
Renderer *-- ColliderRenderer
RenderingResources --|> OnlyOne

ISceneManager --|> OnlyOne
Scene --|> Component
Scene "1" *-- "*" GameObject
SceneManager --|> ISceneManager
SceneManager *-- Scene
SceneManager *-- SceneTransitionAnimation
SceneManager ..> IGameObjectInstantiator
SceneTransitionAnimation o-- Canvas
SceneTransitionAnimation ..> IGameObjectInstantiator

ErrorMessage --|> IErrorMessage
ErrorMessage o-- TextMesh
ErrorMessage ..> IGameObjectInstantiator
FlagManager --|> IFlagManager
IErrorMessage --|> OnlyOne
IFlagManager --|> OnlyOne
IInput --|> OnlyOne
Input --|> IInput
IResources --|> OnlyOne
IResources ..> Model3DSource
IResources ..> ImageSource
IResources ..> VertexShader
IResources ..> PixelShader
IResources ..> Font
ITimer --|> OnlyOne
IWindowController --|> OnlyOne
JsonSerializer o-- IGameObjectFinder
JsonSerializer ..> Component
Resources --|> IResources
Resources "1" *-- "*" Model3DSource
Resources "1" *-- "*" ImageSource
Resources "1" *-- "*" VertexShader
Resources "1" *-- "*" PixelShader
Resources "1" *-- "*" Font
Resources ..> InstancingEffectFactory
Timer --|> ITimer
WindowController --|> IWindowController

```

```mermaid

classDiagram

BoxCollider --|> Component
BoxCollider o-- Transform
BoxCollider "1" o-- "*" ICameraScreen
BoxCollider o-- IColliderRenderer
MeshCollider --|> Component
MeshCollider o-- Transform
MeshCollider "1" o-- "*" ICameraScreen
MeshCollider o-- IColliderRenderer
MeshCollider o-- IResources
SphereCollider --|> Component
SphereCollider o-- Transform
SphereCollider "1" o-- "*" ICameraScreen
SphereCollider o-- IColliderRenderer

```

```mermaid

classDiagram

Component --|> Observer
Component o-- GameObject
Component o-- IGameObjectInstantiator
Component ..> ComponentDesc
Component ..> IGameObjectFinder
ComponentCreatePermit --|> OnlyOne
ComponentDesc o-- GameObject
ComponentDesc o-- IGameObjectInstantiator
ComponentDesc ..> ComponentCreatePermit
ComponentManager --|> IComponentManager
ComponentManager *-- ComponentCreatePermit
ComponentManager "1" o-- "*" Component
ComponentManager o-- IGameObjectInstantiator
ComponentManager ..> ComponentDesc
IComponentManager --|> OnlyOne
IComponentManager ..> Component
IComponentManager ..> GameObject
RectTransform --|> Component
Transform --|> Component

```

```mermaid

classDiagram

GameObject "1" *-- "*" Component
GameObject o-- IComponentManager
GameObject ..> IGameObjectFinder
GameObjectManager --|> IGameObjectManager
GameObjectManager "1" *-- "*" GameObject
GameObjectManager o-- IComponentManager
GameObjectManager o-- IResources
GameObjectManager ..> Component
IGameObjectFinder --|> OnlyOne
IGameObjectFinder ..> GameObject
IGameObjectInstantiator --|> OnlyOne
IGameObjectInstantiator ..> GameObject
IGameObjectManager --|> IGameObjectFinder
IGameObjectManager --|> IGameObjectInstantiator

```

```mermaid

classDiagram

IImageRenderer --|> OnlyOne
IImageRenderer ..> Image
Image --|> Component
Image o-- ImageSource
Image o-- PixelShader
Image o-- RectTransform
Image o-- Canvas
Image o-- IImageRenderer
Image o-- IResources
ImageRenderer --|> IImageRenderer
ImageRenderer "1" o-- "*" Image
ImageRenderer o-- PixelShader

IModel3DRenderer --|> OnlyOne
IModel3DRenderer ..> ICameraScreen
InstancingEffectFactory o-- Model3DSource
Model3D --|> Component
Model3D o-- Transform
Model3D o-- Model3DSource
Model3D "1" o-- "*" ICameraScreen
Model3D o-- IResources
Model3DRenderer --|> IModel3DRenderer
Model3DRenderer "1" o-- "*" ICameraScreen
Model3DRenderer o-- PixelShader
Model3DRenderer o-- VertexShader
Model3DSource o-- PixelShader
Model3DSource o-- VertexShader
Model3DSource ..> InstancingEffectFactory

Particle "1" o-- "*" ICameraScreen
Particle o-- IResources
Particle ..> Transform
ParticleManager --|> Component
ParticleManager "1" *-- "*" Particle
ParticleManager o-- Transform
ParticleManager "1" o-- "*" ICameraScreen
ParticleManager o-- IResources
ParticleSample --|> Particle

PixelShader *-- ConstantBuffer
VertexShader *-- ConstantBuffer

DecorationString "1" *-- "*" TextColorEffect
ITextRenderer --|> OnlyOne
ITextRenderer ..> Text
Text --|> Component
Text *-- DecorationString
Text o-- RectTransform
Text o-- Canvas
Text o-- ITextRenderer
TextOutlineRenderer o-- Text
TextRenderer --|> ITextRenderer
TextRenderer *-- TextRendererHelper
TextRenderer *-- DecorationTextRenderer
TextRenderer "1" o-- "*" Text
TextRendererHelper o-- TextRenderer
TextRendererHelper ..> Text
TextRendererHelper ..> DecorationTextRenderer

ITextMeshRenderer --|> OnlyOne
ITextMeshRenderer ..> TextMesh
TextMesh --|> Component
TextMesh *-- TaggedString
TextMesh o-- Font
TextMesh o-- RectTransform
TextMesh o-- Canvas
TextMesh o-- ITextMeshRenderer
TextMesh o-- IResources
TextMeshRenderer --|> ITextMeshRenderer
TextMeshRenderer *-- TextMeshRendererHelper
TextMeshRenderer "1" o-- "*" TextMesh
TextMeshRenderer o-- PixelShader
TextMeshRendererHelper o-- TextMeshRenderer
TextMeshRendererHelper ..> TextMesh
TextMeshRendererHelper ..> Font

CameraScreen --|> ICameraScreen
Canvas --|> Component
ColliderRenderer --|> IColliderRenderer
ColliderRenderer "1" o-- "*" BoxCollider
ColliderRenderer "1" o-- "*" SphereCollider
ColliderRenderer "1" o-- "*" MeshCollider
DeviceResources --|> OnlyOne
DeviceResources2D --|> OnlyOne
DeviceResources2D o-- DeviceResources
ICameraScreen --|> Component
ICameraScreen o-- IModel3DRenderer
ICameraScreen "1" o-- "*" Model3DSource
ICameraScreen "1" o-- "*" Model3D
ICameraScreen "1" o-- "*" Particle
IColliderRenderer --|> OnlyOne
IColliderRenderer ..> BoxCollider
IColliderRenderer ..> SphereCollider
IColliderRenderer ..> MeshCollider
Renderer --|> OnlyOne
Renderer *-- Model3DRenderer
Renderer *-- ImageRenderer
Renderer *-- TextRenderer
Renderer *-- TextMeshRenderer
Renderer *-- ColliderRenderer
RenderingResources --|> OnlyOne

```

```mermaid

classDiagram

ISceneManager --|> OnlyOne
Scene --|> Component
Scene "1" *-- "*" GameObject
SceneManager --|> ISceneManager
SceneManager *-- Scene
SceneManager *-- SceneTransitionAnimation
SceneManager ..> IGameObjectInstantiator
SceneTransitionAnimation o-- Canvas
SceneTransitionAnimation ..> IGameObjectInstantiator

```

```mermaid

classDiagram

ErrorMessage --|> IErrorMessage
ErrorMessage o-- TextMesh
ErrorMessage ..> IGameObjectInstantiator
FlagManager --|> IFlagManager
IErrorMessage --|> OnlyOne
IFlagManager --|> OnlyOne
IInput --|> OnlyOne
Input --|> IInput
IResources --|> OnlyOne
IResources ..> Model3DSource
IResources ..> ImageSource
IResources ..> VertexShader
IResources ..> PixelShader
IResources ..> Font
ITimer --|> OnlyOne
IWindowController --|> OnlyOne
JsonSerializer o-- IGameObjectFinder
JsonSerializer ..> Component
Resources --|> IResources
Resources "1" *-- "*" Model3DSource
Resources "1" *-- "*" ImageSource
Resources "1" *-- "*" VertexShader
Resources "1" *-- "*" PixelShader
Resources "1" *-- "*" Font
Resources ..> InstancingEffectFactory
Timer --|> ITimer
WindowController --|> IWindowController

```
