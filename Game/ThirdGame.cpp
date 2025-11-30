#include "stdafx.h"
#include "ThirdGame.h"
#include "Player.h"
#include "GameCamera.h"
#include "GoastEnemy.h"
#include "Jumpitem.h"
#include "HPBar.h"
#include "Enemy2.h"
#include "GameOver.h"
#include "ThirdStage.h"
#include "BossEnemy.h"
#include "GoalDoor.h"
#include "FinalClear.h"

ThirdGame::ThirdGame()
{
	m_player = NewGO<Player>(0, "player");

	m_gamecamera = NewGO<GameCamera>(0, "gamecamera");

	m_hpbar = NewGO<HPBar>(0, "hpbar");

	m_thirdstage = NewGO<ThirdStage>(0, "thirdstage");

	m_bossenemy = NewGO<BossEnemy>(0, "bossenemy");

	m_goaldoor = NewGO<GoalDoor>(0, "goaldoor");

	

	//PhysicsWorld::GetInstance()->EnableDrawDebugWireFrame();
	 
}

ThirdGame::~ThirdGame()
{
	if (m_player)
	{
		DeleteGO(m_player);
	}
	
	if (m_gamecamera)
	{
		DeleteGO(m_gamecamera);
	}

	if (m_hpbar)
	{
		DeleteGO(m_hpbar);
	}
	
	if (m_thirdstage)
	{
		DeleteGO(m_thirdstage);
	}

	if (m_bossenemy)
	{
		DeleteGO(m_bossenemy);
	}
	
	if (m_goaldoor)
	{
		DeleteGO(m_goaldoor);
	}
}

void ThirdGame::Update()
{
	m_thirdSecond -= g_gameTime->GetFrameDeltaTime();
	int minute = (int)m_thirdSecond / 60;
	int sec = (int)m_thirdSecond % 60;

	wchar_t text[256];
	swprintf_s(text, 256, L"残り時間 : %02d:%02d", minute, sec);
	m_timerFontRender.SetText(text);
	m_timerFontRender.SetPosition({ 0.0f,480.0f,0.0f });
	m_timerFontRender.SetScale(1.5f);
	m_timerFontRender.SetColor(g_vec4White);
	if (m_thirdSecond < 0 or m_hpbar->m_isgameover == true)
	{
		m_gameover = NewGO<GameOver>(0, "gameover");
		DeleteGO(this);
	}

	wchar_t playertext[256];
	swprintf_s(playertext, 256, L"プレイヤーのポジションx: %.1f y: %.1f z: %.1f", m_player->m_position.x, m_player->m_position.y, m_player->m_position.z);
	m_playerPosFontRender.SetText(playertext);
	m_playerPosFontRender.SetPosition({ -200.0f,-100.0f,0.0f });
	m_playerPosFontRender.SetScale(1.0f);
	m_playerPosFontRender.SetColor(g_vec4White);

	m_player->getJumpItem = true;
	if (m_goaldoor->isDelete == true)
	{
		m_finalclear = NewGO<FinalClear>(0, "finalclear");
		DeleteGO(this);
		return;
	}
}

void ThirdGame::Render(RenderContext& rc)
{
	m_timerFontRender.Draw(rc);
	m_playerPosFontRender.Draw(rc);
}
