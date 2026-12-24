/*
 * FileName:     Player.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/12/24
 * 
 *
 * プレイヤー
 */

#include "Pch.h"
#include "Player.h"

#include "PlayerModel.h"
#include "PlayerWire.h"
#include "../Shadow/Shadow.h"
#include "States/PlayerStates.h"
#include "Scripts/Main/IsDerivedRegister.h"
#include "Scripts/Commons/GameObjects/GameObject.h"
#include "Scripts/Commons/GameObjects/IGameObjectFinder.h"
#include "Scripts/Commons/Renderings/Particle/ParticleManager.h"
#include "Scripts/Commons/Components/Transform.h"
#include "Scripts/Commons/Colliders/BoxCollider.h"
#include "Scripts/Commons/Systems/JsonSerializer.h"

// コンストラクタ
Player::Player(const ComponentDesc& desc)
	: Component{ desc }
	, m_internals{ GetOwner() }
	, m_currentState{}
{
}

// 初期値を設定
void Player::SetSerializeField(const nlohmann::ordered_json& json, Ref<IGameObjectFinder> iGameObjectFinder)
{
	float moveMaxSpeed = m_internals.moveMaxSpeed.GetMin();
	float fallMaxSpeed = m_internals.fallSpeed.GetMax();
	float coyoteTime = m_internals.fallCoyoteTime.GetMax();
	float attackTime = m_internals.attackTimer.GetMax();

	Systems::JsonSerializer serializer{ iGameObjectFinder };
	serializer.AddParameter(Ref{ moveMaxSpeed }, "MoveMaxSpeed");
	serializer.AddParameter(Ref{ m_internals.MOVE_ACCELERATION }, "MoveAcceleration");
	serializer.AddParameter(Ref{ m_internals.DASH_RATIO }, "DashRatio");
	serializer.AddParameter(Ref{ fallMaxSpeed }, "FallMaxSpeed");
	serializer.AddParameter(Ref{ m_internals.FALL_ACCELERATION }, "FallAcceleration");
	serializer.AddParameter(Ref{ m_internals.JUMP_POWER }, "JumpPower");
	serializer.AddParameter(Ref{ m_internals.CAMERA_VELOCITY_COEFFICIENT }, "CameraVelocityCoefficient");
	serializer.AddParameter(Ref{ coyoteTime }, "CoyoteTime");
	serializer.AddParameter(Ref{ attackTime }, "AttackTime");
	serializer.AddParameter(m_internals.CAMERA_SCREEN_REF.Nest(), "CameraScreen");
	serializer.Load(json);

	m_internals.moveMaxSpeed.Initialize(0.0f, moveMaxSpeed, moveMaxSpeed * m_internals.DASH_RATIO);

	m_internals.fallSpeed.Initialize(0.0f, -m_internals.JUMP_POWER * 1.5f, fallMaxSpeed);

	m_internals.fallCoyoteTime.Initialize(0.0f, 0.0f, coyoteTime);
	m_internals.jumpBufferTime.Initialize(0.0f, 0.0f, coyoteTime);

	m_internals.attackTimer.Initialize(0.0f, 0.0f, attackTime);
}

// 初期化処理
void Player::Initalize(Ref<IGameObjectFinder> iGameObjectFinder)
{
	m_internals.transformRef = GetOwner()->GetComponent<Transform>();
	m_internals.boxColliderRef = GetOwner()->GetComponent<Colliders::BoxCollider>();
	m_internals.particleManagerRef = GetOwner()->GetComponent<Renderings::ParticleManager>();

	m_internals.rotation.SetValue(m_internals.transformRef->GetRotation());

	// 当たり判定の更新
	m_internals.boxColliderRef->ApplyTransform();

	// モデルの生成
	Ref obj = Instantiate("Prefab_PlayerModel");
	m_internals.modelRef = obj->GetComponent<PlayerModel>();
	m_internals.modelRef->SetParticleManagerRef(m_internals.particleManagerRef);

	// 糸の生成
	obj = Instantiate("Prefab_PlayerWire");
	m_internals.wireRef = obj->GetComponent<PlayerWire>();

	// カメラを設定
	m_internals.boxColliderRef->AddICameraScreenRef(Ref<const Renderings::ICameraScreen>{ m_internals.CAMERA_SCREEN_REF.GetValue() });
	m_internals.particleManagerRef->AddICameraScreenRef(Ref<const Renderings::ICameraScreen>{ m_internals.CAMERA_SCREEN_REF.GetValue() });
	m_internals.modelRef->AddICameraScreenRef(Ref<const Renderings::ICameraScreen>{ m_internals.CAMERA_SCREEN_REF.GetValue() });
	m_internals.wireRef->AddICameraScreen(Ref<const Renderings::ICameraScreen>{ m_internals.CAMERA_SCREEN_REF.GetValue() });

	// 影を追加
	iGameObjectFinder->Find("ShadowManager")->AcceptMessage("AddShadow", Shadow{ m_internals.transformRef, 0.75f });

	// 現在の状態を初期化
	SetState(std::make_unique<PlayerStateOnGround>());
}

// 更新処理
void Player::Update(float elapsedTime, const Math::Vector3& move, bool isDash, bool isJump)
{
	// 座標表示
	if constexpr (true)
	{
		Math::Vector3 position = m_internals.transformRef->GetPosition();
		OutputDebugStringW(Utility::FormatWString(L"%f, %f, %f\n", position.x, position.y, position.z).c_str());
	}

	// 入力を受け取る
	m_internals.MOVE = move;
	m_internals.IS_DASH = isDash;
	m_internals.IS_JUMP = isJump;

	// 状態ごとの処理
	m_currentState->Update(Ref{ m_internals }, elapsedTime);

	// 次の状態に遷移
	std::unique_ptr<Systems::State<PlayerInternals>> nextState{ m_currentState->MoveNextState() };
	if (nextState)
	{
		PlayerState* pNextState = static_cast<PlayerState*>(nextState.release());
		SetState(std::unique_ptr<PlayerState>{ pNextState });
	}
}

// 座標補正
void Player::PositionCorrect(float distance, const Math::Vector3& direction, bool isWall)
{
	m_currentState->PositionCorrect(Ref{ m_internals }, distance, direction, isWall);
}

// メッシュによる座標補正
void Player::MeshCorrect(const Mesh& mesh)
{
	// 直方体
	const Math::Box& box = GetBox();
	// 外接する非回転直方体（少し広めに）
	Math::NonRotatingBox nonRotatingBox = m_internals.boxColliderRef->GetWorldBox().CreateNonRotatingBox();
	nonRotatingBox.size *= 1.2f;

	for (int i = 0; i < mesh.v.size(); i++)
	{
		if (!Math::Geometry::IsCollide(nonRotatingBox, mesh.GetNonRotatingBox(i)))
		{
			continue;
		}

		const auto& vertices = mesh.v.at(i);
		const auto& faces = mesh.f.at(i);

		// 壁
		std::vector<Math::Triangle> walls{};
		// 床
		std::vector<Math::Triangle> floors{};

		for (const auto& face : faces)
		{
			// メッシュの三角形を取得
			Math::Triangle triangle = Math::Triangle{ vertices.at(face.at(0)), vertices.at(face.at(1)) , vertices.at(face.at(2)) };
			// 壁で押し出したあと床の判定を拾わないように少し余分に押し出すために法線方向に移動させる
			triangle += triangle.GetNormal() * 0.01f;
			// 外接する非回転直方体が触れていなければ何もしない
			if (!Math::Geometry::IsCollide(nonRotatingBox, triangle.CreateNonRotatingBox()))
			{
				continue;
			}

			float cos = triangle.GetNormal().Dot(Math::Vector3::Down);

			// 法線の角度が 45° 以上なら床、でなければ壁
			if (cos < -1.0f / 1.41421356f)
			{
				floors.push_back(triangle);
			}
			else
			{
				walls.push_back(triangle);
			}
		}

		// 壁
		for (const auto& wall : walls)
		{
			Math::Vector3 direction{};

			float distance = Math::Geometry::Distance(wall, box, &direction);

			// 座標補正
			PositionCorrect(distance, direction, true);
		}

		// 最短距離
		float distance = Math::INFTY;
		// 押出方向
		Math::Vector3 direction{};

		// 床
		for (const auto& floor : floors)
		{
			Math::Vector3 newDirection = Math::Vector3::Down;

			float newDistance = Math::Geometry::AngledDistance(box, floor, newDirection);

			// 最短距離を更新
			if (newDistance < distance && newDistance > -1.5f)
			{
				distance = newDistance;
				direction = newDirection;
			}
		}
		// 座標補正
		PositionCorrect(distance, direction);
	}

	// 次の状態に遷移
	std::unique_ptr<Systems::State<PlayerInternals>> nextState{ m_currentState->MoveNextState() };
	if (nextState)
	{
		PlayerState* pNextState = static_cast<PlayerState*>(nextState.release());
		SetState(std::unique_ptr<PlayerState>{ pNextState });
	}
}

// モデルの更新
void Player::UpdateModel(float elapsedTime)
{
	m_internals.modelRef->SetTransform(m_internals.transformRef.Const());
	m_internals.modelRef->Update(elapsedTime, Ref{ *this }.Const());
}

// 糸を伸ばす
void Player::ExpandWire(const Math::Vector3& targetPosition, PlayerInternals::TargetType targetType)
{
	m_internals.canExpandWire = false;
	SetState(std::make_unique<PlayerStateExpandWire>(targetPosition, targetType));
}

// 敗北する
void Player::Defeat()
{
	SetState(std::make_unique<PlayerStateFreeze>());
}

// 落下判定床チェック
void Player::DeathFloorCheck(const Math::Box& deathFloor)
{
	// プレイヤーの直方体
	const Math::Box& playerBox = GetBox();

	// 外接する非回転直方体同士が触れていなければ何もしない
	if (!Math::Geometry::IsCollide(playerBox.CreateNonRotatingBox(), deathFloor.CreateNonRotatingBox()))
	{
		return;
	}

	// 直方体同士が触れていたら落花死
	if (Math::Geometry::IsCollide(playerBox, deathFloor))
	{
		SetState(std::make_unique<PlayerStateDefeat>(true));
	}
}

// 座標を設定
void Player::SetPosition(const Math::Vector3& position)
{
	m_internals.transformRef->SetPosition(position);
	m_internals.boxColliderRef->ApplyTransform();
}

// 中心座標を取得
const Math::Vector3& Player::GetPosition() const
{
	return m_internals.boxColliderRef->GetWorldBox().position;
}

// 当たり判定を取得
const Math::Box& Player::GetBox() const
{
	return m_internals.boxColliderRef->GetWorldBox();
}

// 移動速度の比率を取得
float Player::GetMoveVelocityRatio() const
{
	return m_internals.moveVelocity.Length() / m_internals.moveMaxSpeed.GetMin();
}

// 移動速度を取得
Math::Vector3 Player::GetMoveVelocity() const
{
	if (IsState<PlayerStateExpandWire>())
	{
		return m_internals.wireRef->GetPlayerVelocity();
	}
	return m_internals.moveVelocity;
}

// カメラの目標座標を取得
Math::Vector3 Player::GetCameraTarget() const
{
	return GetPosition() + Math::Vector3::Up * GetBox().size.y + (m_internals.moveVelocity + m_internals.fallSpeed * Math::Vector3::Down) * m_internals.CAMERA_VELOCITY_COEFFICIENT;
}

// 糸の線を取得
std::optional<Math::Line> Player::GetWireLine() const
{
	if (IsState<PlayerStateExpandWire>())
	{
		return Math::Line{ m_internals.wireRef->GetPlayerPosition(), m_internals.wireRef->GetCurrentPosition() };
	}
	else
	{
		return std::nullopt;
	}
}

// 状態を変更
void Player::SetState(std::unique_ptr<PlayerState> state)
{
	if (m_currentState != nullptr)
	{
		m_currentState->Exit(Ref{ m_internals });
	}
	m_currentState = std::move(state);
	m_currentState->Enter(Ref{ m_internals });
}
