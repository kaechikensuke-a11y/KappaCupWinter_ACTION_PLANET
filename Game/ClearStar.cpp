#include "stdafx.h"
#include "ClearStar.h"
#include "Game.h"
#include "Player.h"
#include "GameClear.h"

namespace
{
	//const Vector3 FIRSTPOSITION = { -1300.0f,803.9f,2000.2f };
	const Vector3 FIRSTPOSITION = { -12.0f,0.9f,5.2f };
	const float KEY_DISTANCE = { 40.0f };
	const float KEY_ROTATION = { 5.0f };
}

bool ClearStar::Start()
{
	m_keyModelRender.Init("Assets/modelData/Key.tkm");
	m_position = FIRSTPOSITION;
	m_keyModelRender.Update();

	m_player = FindGO<Player>("player");
	return true;
}

void ClearStar::Update()
{
	Move();
	Rotation();

	if (m_player == nullptr)
	{
		return;
	}

Vector3 diff = m_position - m_player->m_position;

if (diff.Length() <= KEY_DISTANCE)
{
	Clear();
}

	m_keyModelRender.Update();
}

void ClearStar::Move()
{
	m_keyModelRender.SetPosition(m_position);
}

void ClearStar::Rotation()
{
	m_rotation.AddRotationDegY(KEY_ROTATION);
	m_keyModelRender.SetRotation(m_rotation);
}

void ClearStar::Clear()
{
	GameClear* gameclear = NewGO<GameClear>(0, "gameclear");

	isEnd = true;

	DeleteGO(this);

}

void ClearStar::Render(RenderContext& rc)
{
	m_keyModelRender.Draw(rc);
}