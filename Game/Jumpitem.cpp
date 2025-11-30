#include "stdafx.h"
#include "Jumpitem.h"
#include "Game.h"
#include "SecondGame.h"
#include "Player.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"

namespace 
{
	const Vector3 FIRST_ITEM_POS = { -2043.0f, 400.0f, -537.2f };
	const float PICKUP_DISTANCE  = { 40.0f };
	const float ROTATIONOBJECT   = { 10.0f };
}


bool Jumpitem::Start()
{
	m_JumpRender.Init("Assets/modelData/shoesItem.tkm");
	g_soundEngine->ResistWaveFileBank(7, "Assets/sound/itemGet.wav");
	m_position = FIRST_ITEM_POS;
	m_JumpRender.SetPosition(m_position);
	m_JumpRender.Update();

	m_player = FindGO<Player>("player");
	return true;
}

void Jumpitem::Update()
{
	Move();
	Rotation();
	
	if (m_player == nullptr)
	{
		return;
	}
	
	Vector3 diff = m_position - m_player->m_position;
	
	if (diff.Length() <= PICKUP_DISTANCE)
	{
		m_player->getJumpItem = true;
		SoundSource* item = NewGO<SoundSource>(7);
		item->Init(7);
		item->Play(false);
		DeleteGO(this);
	}

	m_JumpRender.Update();
}

void Jumpitem::Move()
{
	m_JumpRender.SetPosition(m_position);
}

void Jumpitem::Rotation()
{
	m_rotation.AddRotationDegY(ROTATIONOBJECT);
	m_JumpRender.SetRotation(m_rotation);
}

void Jumpitem::Render(RenderContext& rc)
{
	m_JumpRender.Draw(rc);
}