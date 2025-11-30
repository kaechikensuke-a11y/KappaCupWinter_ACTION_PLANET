#include "stdafx.h"
#include "GoalDoor.h"
#include "Player.h"
#include "ThirdGame.h"
#include "FinalClear.h"
#include "BossEnemy.h"
namespace
{
	const Vector3 FIRSTPOS = Vector3{ 10000.0f,-27.0f,10000.0f };
	const Vector3 DOORPOS = Vector3{ 0.0f,-27.0f,0.0f };
	const Vector3 SCALL = Vector3{ 5.0f,5.0f,5.0f };
	const float DISTANCE = { 30.0f };
}

bool GoalDoor::Start()
{
	m_DoorModelRender.Init("Assets/modelData/Door.tkm"); 
	m_position = FIRSTPOS;
	m_DoorModelRender.SetPosition(m_position);
	m_DoorModelRender.SetScale(SCALL);
	m_DoorModelRender.Update();

	m_player = FindGO<Player>("player");
	return true;
}

void GoalDoor::Update()
{
	if (m_player == nullptr)
	{
		return;
	}
	if (!m_bossenemy) {
		m_bossenemy = FindGO<BossEnemy>("bossenemy");
	}	
	if (m_bossenemy) {
		if (m_bossenemy->m_isdead)
		{
			isKillBossEnemy = true;
			m_position = DOORPOS;
			m_DoorModelRender.SetPosition(m_position);
			DeleteGO(m_bossenemy);
		}
	}
	

	if (isKillBossEnemy) {

		Vector3 diff = m_position - m_player->m_position;
		if (diff.Length() <= DISTANCE)
		{
			Clear();
		}
	}
	
	m_DoorModelRender.Update();
}

void GoalDoor::Clear()
{
	isDelete = true;
	//DeleteGO(this);
}

void GoalDoor::Render(RenderContext& rc)
{
		m_DoorModelRender.Draw(rc);
}
