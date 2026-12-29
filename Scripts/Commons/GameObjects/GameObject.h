/*
 * FileName:     GameObject.h
 * Author:       Takao Hayata
 * Last Updated: 2026/12/29
 *
 * ゲームオブジェクト
 */

#pragma once

#include "../Components/IComponentManager.h"

namespace Components
{
	class Component;
}

namespace GameObjects
{

	// ゲームオブジェクト
	class GameObject
	{

	public:


		/* メンバ関数 */

		// コンストラクタ
		GameObject(Ref<IComponentManager> iComponentManager);

		// 初期化処理
		void Initialize(Ref<IGameObjectFinder> iGameObjectFinder);

		// 名前を設定
		void SetName(const std::string& name) { m_name = name; }
		// 名前を取得
		const std::string& GetName() const { return m_name; }

		// メッセージを受け取る
		void AcceptMessage(const std::string& message, const std::any& value = {}) const;

		// コンポーネントを取得
		template<typename TComponent> requires IsDerived<TComponent, Component>
		Ref<TComponent> GetComponent()
		{
			auto it = m_componentRefs.find(typeid(Ref<TComponent>));
			if (it == m_componentRefs.end())
			{
				return m_iComponentManager->GetNullComponent<TComponent>(true);
			}
			return it->second.ReinterpretCast<TComponent>();
		}
		// 変更不可コンポーネントを取得
		template<typename TComponent> requires IsDerived<TComponent, Component>
		Ref<const TComponent> GetConstComponent() const
		{
			auto it = m_componentRefs.find(typeid(Ref<TComponent>));
			if (it == m_componentRefs.end())
			{
				return m_iComponentManager->GetNullComponent<TComponent>(true).Const();
			}
			return it->second.ReinterpretCast<TComponent>().Const();
		}
		// コンポーネント取得を試みる
		template<typename TComponent> requires IsDerived<TComponent, Component>
		TComponent* TryGetComponent()
		{
			auto it = m_componentRefs.find(typeid(Ref<TComponent>));
			if (it == m_componentRefs.end())
			{
				return nullptr;
			}
			return it->second.ReinterpretCast<TComponent>().Get();
		}
		// 変更コンポーネント取得を試みる
		template<typename TComponent> requires IsDerived<TComponent, Component>
		const TComponent* TryGetConstComponent() const
		{
			auto it = m_componentRefs.find(typeid(Ref<TComponent>));
			if (it == m_componentRefs.end())
			{
				return nullptr;
			}
			return it->second.ReinterpretCast<TComponent>().Get();
		}

		// コンポーネントを追加
		template<typename TComponent> requires IsDerived<TComponent, Component>
		Ref<TComponent> AddComponent()
		{
			auto it = m_componentRefs.find(typeid(Ref<TComponent>));
			if (it != m_componentRefs.end())
			{
				return it->second.ReinterpretCast<TComponent>();
			}

			// コンポーネントを生成
			auto component = m_iComponentManager->Create<TComponent>(Ref{ *this });
			Ref componentRef{ *component.get() };

			// コンポーネントを追加
			m_components.emplace(componentRef, std::move(component));
			// 取得用リストに追加
			AddComponentRef<TComponent>(componentRef);

			return componentRef.ReinterpretCast<TComponent>();
		}

		// 未参照コンポーネントを取得
		template<typename TComponent> requires IsDerived<TComponent, Component>
		Ref<TComponent> GetNullComponent() const
		{
			return m_iComponentManager->GetNullComponent<TComponent>();
		}

		// ゲームオブジェクトを破棄
		void Destroy() const;

		// 破棄時の処理を追加
		void AddMethodWhenDestroy(const std::function<void()>& Method);


	private:


		/* メンバ関数 */

		// コンポーネントを取得用リストに追加
		template<typename TComponent> requires IsDerived<TComponent, Component>
		void AddComponentRef(Ref<Component> componentRef)
		{
			m_componentRefs.emplace(typeid(Ref<TComponent>), componentRef);
			// 親コンポーネントが見つかったら
			if constexpr (requires{ typename TComponent::Base; })
			{
				using Base = TComponent::Base;

				AddComponentRef<Base>(componentRef);
			}
		}


		/* メンバ変数 */

		// 名前
		std::string m_name;

		// コンポーネント
		std::unordered_map<Ref<Component>, std::unique_ptr<Component>> m_components;

		// コンポーネントの取得用
		std::unordered_map<std::type_index, Ref<Component>> m_componentRefs;

		// コンポーネント管理インタフェース
		const Ref<IComponentManager> m_iComponentManager;

		// 破棄時の処理
		std::vector<std::function<void()>> m_MethodsWhenDestroy;

	};
}
