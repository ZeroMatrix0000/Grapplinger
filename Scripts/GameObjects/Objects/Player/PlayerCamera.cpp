/*
 * FileName:     PlayerCamera.cpp
 * Author:       Takao Hayata
 * Last Updated: 2026/11/21
 *
 * プレイヤーカメラ
 */

#include "Pch.h"
#include "PlayerCamera.h"

#include "Scripts/Commons/GameObjects/GameObject.h"
#include "Scripts/Commons/Systems/IsDerivedRegister.h"

// コンストラクタ
PlayerCamera::PlayerCamera(const ComponentDesc& desc)
	: Component{ desc }
	, m_target{}
	, m_rotationYDeg{}
	, m_rotationXDeg{}
	, m_distance{}
	, m_maxDistance{}
	, m_isFixed{}
	, m_eyePosition{}
	, m_camera{}
	, m_isEasing{}
	, m_easingCamera{}
	, m_cameraScreenRef{ GetOwner()->GetNullComponent<Renderings::CameraScreen<Camera::EulerTargetCamera>>() }
{
}

// 初期値を設定
void PlayerCamera::SetSerializeField(const nlohmann::ordered_json& json, Ref<IGameObjectFinder> iGameObjectFinder)
{
}

// 初期化処理
void PlayerCamera::Initalize(Ref<IGameObjectFinder> iGameObjectFinder)
{
	// カメラ画面を取得
	m_cameraScreenRef = GetOwner()->GetComponent<Renderings::CameraScreen<Camera::EulerTargetCamera>>();
	// カメラ
	const auto& camera = m_cameraScreenRef->GetCamera();

	m_target = camera.position;
	m_rotationYDeg.Initialize(camera.rotation.y, 0.0f, 360.0f);
	m_rotationXDeg.Initialize(camera.rotation.x, -80.0f, 45.0f);
	m_distance = camera.distance;
	m_maxDistance = camera.distance;

	m_isFixed = false;
	m_isEasing = false;

	m_camera.SetValue(camera);
}

// 更新処理
void PlayerCamera::Update(float elapsedTime)
{
	if (m_isEasing)
	{
		m_easingCamera.Tick(elapsedTime);
		m_cameraScreenRef->SetCamera(m_easingCamera.GetMovement());
	}
	else
	{
		// カメラを更新
		//m_camera.SetValue(Camera::EulerTargetCamera{ m_target, Math::Euler{ m_rotationXDeg, m_rotationYDeg, 0.0f }, m_distance });
		m_camera.SetTarget(Camera::EulerTargetCamera{ m_target, Math::Euler{ m_rotationXDeg, m_rotationYDeg, 0.0f }, m_distance }, 250.0f, 30.0f);
		m_camera.Tick(elapsedTime);
		m_cameraScreenRef->SetCamera(m_camera.GetCurrent());
	}
}

// 回転
void PlayerCamera::Rotate(const Math::Vector2& rotate)
{
	if (m_isEasing)
	{
		return;
	}

	// 回転量
	m_rotationYDeg -= rotate.x;
	m_rotationXDeg -= rotate.y;
}

// メッシュによる座標補正
void PlayerCamera::MeshCorrect(const Mesh& mesh, const Math::Vector3& centerPosition)
{
	if (m_isFixed || m_isEasing)
	{
		return;
	}

	// レイの方向
	Math::Vector3 direction = Math::Vector3::Transform(Math::Vector3::UnitZ, Math::Euler{ m_rotationXDeg, m_rotationYDeg, 0.0f }.CreateQuaternion());

	// 中心の差分
	Math::Vector3 centerPositionDisplacement = centerPosition - m_target;
	centerPositionDisplacement.y = 0;
	// 最短距離
	float minDistance;
	if (centerPositionDisplacement.LengthSquared() < Math::EPSILON)
	{
		minDistance = 0;
	}
	else
	{
		minDistance = Math::Clamp(centerPositionDisplacement.Length() / centerPositionDisplacement.Dot(direction), 0.0f, m_maxDistance);
	}


	// 方向指定最短距離
	float angledDistance = Math::INFTY;

	Math::NonRotatingBox nonRotatingBox{ m_target, Math::Vector3::One * m_maxDistance };

	for (int i = 0; i < mesh.v.size(); i++)
	{
		if (!Math::Geometry::IsCollide(nonRotatingBox, mesh.GetNonRotatingBox(i)))
		{
			continue;
		}

		const auto& vertices = mesh.v.at(i);
		const auto& faces = mesh.f.at(i);

		for (const auto& face : faces)
		{
			// メッシュの三角形を取得
			Math::Triangle triangle = Math::Triangle{ vertices.at(face.at(0)), vertices.at(face.at(1)), vertices.at(face.at(2)) };
			// 地面から少し離れさせるために法線方向に移動させる
			triangle += triangle.GetNormal() * 0.05f;

			float newDistance = Math::Geometry::AngledDistance(m_target, triangle, direction);

			if (newDistance > minDistance && direction.Dot(triangle.GetNormal()) < 0.0f)
			{
				angledDistance = Math::Min(angledDistance, newDistance);
			}
		}
	}

	m_distance = Math::Min(angledDistance, m_maxDistance);
}

// ターゲットの位置を変更
void PlayerCamera::SetTarget(const Math::Vector3& target)
{
	m_target = target;

	// 固定カメラの計算
	if (m_isFixed)
	{
		Math::Vector3 direction = m_eyePosition - m_target;
		m_distance = direction.Length();

		m_rotationXDeg = Math::Rad2Deg(Math::Arcsin(-direction.y / m_distance));
		m_rotationYDeg = Math::Rad2Deg(Math::Arctan2(direction.x, direction.z));
	}
}

// カメラを移動
void PlayerCamera::SetPosition(const Math::Vector3& position)
{
	Camera::EulerTargetCamera camera = m_camera.GetCurrent();
	camera.position = position;
	m_camera.SetValue(camera);

	m_cameraScreenRef->SetCamera(m_camera.GetCurrent());
}

// カメラを固定
void PlayerCamera::FixEyePosition()
{
	m_isFixed = true;
	m_eyePosition = m_camera.GetCurrent().GetEyePosition();
	m_rotationXDeg.Initialize(m_rotationXDeg, -180.0f, 180.0f);
}

// イージングスタート
void PlayerCamera::BeginEasing(const Camera::EulerTargetCamera& value, float time, Easing::Type type, Easing::InOut inOut)
{
	m_isEasing = true;
	m_easingCamera.SetMovement(m_cameraScreenRef->GetCamera(), value, time, type, inOut);
}

// イージング終了
void PlayerCamera::EndEasing()
{
	m_isEasing = false;
}

// カメラを取得
const Math::Euler& PlayerCamera::GetRotation() const
{
	return m_cameraScreenRef->GetCamera().rotation;
}
