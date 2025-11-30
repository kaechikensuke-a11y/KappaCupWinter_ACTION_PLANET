#include "stdafx.h"
#include "SecondGame.h"
#include "Player.h"
#include "GameCamera.h"
#include "GoastEnemy.h"
#include "SecondStage.h"
#include "Jumpitem.h"
#include "HPBar.h"
#include "Enemy2.h"
#include "GameOver.h"
#include "SecondClear.h"
namespace
{
	const int enemyPos = 20;
	const int jumpEnemyPos = 19;
	Vector3 PLAYERPOS = { 0.0f, 150.0f, 0.0f };
	Vector3 ENEMYPOS[enemyPos] =
	{
		{ 281.0f, 468.9f,  87.8f},
		{ 454.2f, 468.9f,-516.3f},
		{-374.0f, 468.9f,-428.6f},
		{-838.5f,1060.0f,-516.0f},
		{-340.4f,1060.0f,-978.4f},
		{ 401.2f,1060.0f,-884.9f},
		{1023.8f,1060.0f,-212.5f},
		{ 704.4f,1060.0f, 562.3f},
		{ 120.4f,1060.0f, 572.5f},
		{1649.9f,1642.9f,352.6f},
		{60.0f,1642.9f,1500.0f},
		{1514.7f,2241.7f,769.2},
		{1606.6f,2241.7f,-175.5f},
		{1695.2f,2241.7f,-468.5f},
		{1623.0f,1642.0f,-755.0f},
		{1612.0f,1642.0f,-1315.0f},
		{-883.0f,2241.0f,-1761.0f},
		{-1200.0f,2241.0f,-827.0f},
		{-1511.0f,2241.0f,-1132.0f},
		{704.0f,2241.0f,1468.0f},
	};

	Vector3 JUMPENEMYPOS[jumpEnemyPos] =
	{
		{-5.9f,-3.5f,218.3f},
		{55.2f,478.9f,-582.3f},
		{509.1f,478.9f,-546.1f},
		{-330.1f,478.9f,-546.1f},
		{103.7f,1060.0f,909.6f},
		{1006.6f,1060.0f,909.6f},
		{1109.4f,1060.0f,787.8f},
		{138.5f,1060.0f,-1182.7f},
		{-911.9f,1060.0f,-1148.6f},
		{274.7f,1642.9f,1219.7f},
		{1413.8f,1642.9f,237.3f},
		{1356.3f,2241.7f,965.5f},
		{1358.0f,2241.7f,-468.5f},
		{1396.5f,2241.7f,-1653.1f},
		{-970.0f,1060.9f,-365.5f},
		{-228.3f,1642.9f,-1427.2f},
		{919.7f,1642.9f,-1418.2f},
		{1498.9f,1642.9f,-1111.4f},
		{-648.4f,2241.7f,-1409.1f},

	};


}


SecondGame::SecondGame()
{
	m_player = NewGO<Player>(0, "player");

	m_gamecamera = NewGO<GameCamera>(0, "gamecamera");

	for (int i = 0; i < enemyPos; i++)
	{
		m_goastenemy[i] = NewGO<GoastEnemy>(0, "goastenemy");
		m_goastenemy[i]->SetPosition(ENEMYPOS[i]);
	}

	m_secondstage = NewGO<SecondStage>(0, "secondstage");

	m_hpbar = NewGO<HPBar>(0, "hpbar");
	for (int i = 0; i < jumpEnemyPos; i++)
	{
		m_enemy2[i] = NewGO<Enemy2>(0, "enemy2");
		m_enemy2[i]->SetPosition(JUMPENEMYPOS[i]);
	}

	m_secondclear = NewGO<SecondClear>(0, "secondclear");
	
	//PhysicsWorld::GetInstance()->EnableDrawDebugWireFrame();
}

SecondGame::~SecondGame()
{

	DeleteGO(m_player);
	DeleteGO(m_gamecamera);
	for (int i = 0; i < enemyPos; i++)
	{
		DeleteGO(m_goastenemy[i]);
	};
	for (int i = 0; i < jumpEnemyPos; i++)
	{
		DeleteGO(m_enemy2[i]);
	};
	DeleteGO(m_secondstage);
	DeleteGO(m_hpbar);
	DeleteGO(m_secondclear);

	


}

bool SecondGame::Start()
{
	return true;
}

void SecondGame::Update()
{
	/* 制限時間の処理 */
	m_timerSecond -= g_gameTime->GetFrameDeltaTime();
	int minute = (int)m_timerSecond / 60;
	int sec = (int)m_timerSecond % 60;

	wchar_t text[256];
	swprintf_s(text, 256, L"残り時間 : %02d:%02d", minute, sec);
	m_timerFontRender.SetText(text);
	m_timerFontRender.SetPosition({0.0f,480.0f,0.0f});
	m_timerFontRender.SetScale(1.5f);
	m_timerFontRender.SetColor(g_vec4White);
	if (m_timerSecond < 0 or m_hpbar->m_isgameover == true)
	{
		m_gameover = NewGO<GameOver>(0, "gameover");
		DeleteGO(this);
	}

	//wchar_t playertext[256];
	//swprintf_s(playertext, 256, L"プレイヤーのポジションx: %.1f y: %.1f z: %.1f", m_player->m_position.x, m_player->m_position.y, m_player->m_position.z);
	//m_playerPosFontRender.SetText(playertext);
	//m_playerPosFontRender.SetPosition({ -200.0f,-100.0f,0.0f });
	//m_playerPosFontRender.SetScale(1.0f);
	//m_playerPosFontRender.SetColor(g_vec4White);

	m_player->getJumpItem = true;

	if (m_secondclear->isEnd == true)
	{
		DeleteGO(this);
	}


}

void SecondGame::Render(RenderContext& rc)
{
	//m_playerPosFontRender.Draw(rc);
	m_timerFontRender.Draw(rc);
}
