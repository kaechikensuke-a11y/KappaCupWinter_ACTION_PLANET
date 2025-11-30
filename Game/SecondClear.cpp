#include "stdafx.h"
#include "SecondClear.h"
#include "Game.h"
#include "Player.h"
#include "SecondGameClear.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"


namespace
{
	//const Vector3 FIRSTPOSITION = { 3630.0f,2925.2f,-3786.1f };
	const Vector3 FIRSTPOSITION = { 0.0f,0.2f,0.1f };
	const Vector3 KEY_SCALE     = {   5.0f,   5.0f,    5.0f };
	//const float KEY_DISTANCE    = {  45.0f };
	const float KEY_DISTANCE    = {  545.0f };
	const float KEY_ROTATION    = {   5.0f };
}

bool SecondClear::Start()
{
	m_secondKeyModelRender.Init("Assets/modelData/key.tkm");
	g_soundEngine->ResistWaveFileBank(8, "Assets/sound/itemGet.wav");
	m_position = FIRSTPOSITION;
	//m_secondKeyModelRender.SetPosition(m_position);
	m_secondKeyModelRender.Update();

	m_player = FindGO<Player>("player");
	return true;
}

void SecondClear::Update()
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
	m_secondKeyModelRender.Update();
}

void SecondClear::Move()
{
	m_secondKeyModelRender.SetPosition(m_position);
	m_secondKeyModelRender.SetScale(KEY_SCALE);
}

void SecondClear::Rotation()
{
	m_rotation.AddRotationDegY(KEY_ROTATION);
	m_secondKeyModelRender.SetRotation(m_rotation);
}

void SecondClear::Clear()
{
	SoundSource* jumpbgm = NewGO<SoundSource>(8);
	jumpbgm->Init(8);
	jumpbgm->Play(false);
	SecondGameClear* secondgameclear = NewGO<SecondGameClear>(0, "secondgameclear");

	isEnd = true;

	DeleteGO(this);
}

void SecondClear::Render(RenderContext& rc)
{
	m_secondKeyModelRender.Draw(rc);
}
