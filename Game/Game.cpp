#include "stdafx.h"
#include "Game.h"
#include "Player.h"
#include "BackGround.h"
#include "GameCamera.h"
#include "Jumpitem.h"
#include "GoastEnemy.h"
#include "ClearStar.h"
#include "GameOver.h"
#include "nature/SkyCube.h"
#include "HPBar.h"
#include "LifeManager.h"
#include "Enemy2.h"
#include "BossEnemy.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"
namespace
{
	const int enemyPos = 10;
	Vector3 ENEMYPOSITION[enemyPos] =
	{
		{  793.0f, 30.0f,-234.0f},
		{-1714.0f, 30.0f,-150.0f},
		{-1708.0f, 30.0f,2352.7f},
		{  627.0f, 30.0f,2321.0f},
		{ -616.7f, 30.0f,2018.0f},
		{ -974.0f,273.6f, 388.8f},
		{  112.5f,716.3f,1016.0f},
		{ -906.7f,273.6f,1320.4f},
		{-1692.0f, 66.3f,-541.9f},
		{  119.5f,716.3f, 189.1f}
	};
	Vector3 ENEMY2POS = { 790.0f,-150.0f,-230.0f };
}

Game::Game()
{
	m_player = NewGO<Player>(0, "player");

	m_gamecamera = NewGO<GameCamera>(0, "gamecamera");

	m_background = NewGO<BackGround>(0, "background");

	m_jumpitem = NewGO<Jumpitem>(0, "jumpitem");
	for (int i = 0; i < 10; i++)
	{
		m_goastenemy[i] = NewGO<GoastEnemy>(0, "goastenemy");
		//敵の配列を10個作る＆初期値の座標も。
		m_goastenemy[i]->SetPosition(ENEMYPOSITION[i]);
	}
	m_clearstar = NewGO<ClearStar>(0, "clearstar");

	m_hpbar = NewGO<HPBar>(0, "hpbar");

	m_lifemanager = NewGO<LifeManager>(0, "lifemanager");

	g_soundEngine->ResistWaveFileBank(2, "Assets/sound/firstStage.wav");
	bgm = NewGO<SoundSource>(0);
	bgm->Init(0);
	bgm->Play(true);

	//m_enemy2 = NewGO<Enemy2>(0, "enemy2");
	//m_enemy2->SetPosition(ENEMY2POS);
	//m_bossenemy = NewGO<BossEnemy>(0, "bossenemy");
	//m_bossenemy->SetPosition(ENEMY2POS);

}

Game::~Game()
{
	DeleteGO(m_player);
	DeleteGO(m_gamecamera);
	DeleteGO(m_background);
	DeleteGO(m_jumpitem);
	for (int i = 0; i < 10; i++)
	{
		DeleteGO(m_goastenemy[i]);
	};
	DeleteGO(m_clearstar);
	DeleteGO(m_hpbar);
}

bool Game::Start()
{

	InitSky();

	return true;
}


void Game::Update()
{
	//当たり判定を可視化する。
	//PhysicsWorld::GetInstance()->EnableDrawDebugWireFrame();

	// g_renderingEngine->DisableRaytracing();

	m_timer -= g_gameTime->GetFrameDeltaTime();
	int minute = (int)m_timer / 60; //秒数から60引いて分数の計算をする
	int sec = (int)m_timer % 60;//その余りが秒数になる

	wchar_t text[256];//wchar_tはUnicode対応の文字型
	swprintf_s(text, 256, L"残り時間 : %02d:%02d", minute, sec);//日本語を扱うためのswprintf_s
	m_timerRender.SetText(text);
	m_timerRender.SetPosition({ 0.0f, 480.0f, 0.0f });
	m_timerRender.SetScale(1.5f);
	m_timerRender.SetColor(g_vec4White);
	if (m_timer < 0 or m_hpbar->m_isgameover == true)
	{
		m_gameover = NewGO<GameOver>(0, "gameover");
		DeleteGO(bgm);
		DeleteGO(this);
	}

	/*wchar_t playertext[256];
	swprintf_s(playertext, 256, L"プレイヤーのポジションx: %.1f y: %.1f z: %.1f", m_player->m_position.x, m_player->m_position.y, m_player->m_position.z);
	m_playerPosFontRender.SetText(playertext);
	m_playerPosFontRender.SetPosition({ -200.0f,-100.0f,0.0f });
	m_playerPosFontRender.SetScale(1.0f);\
	m_playerPosFontRender.SetColor(g_vec4White);*/

	if (m_clearstar->isEnd==true)
	{
		DeleteGO(bgm);
		DeleteGO(this);
	}
}

void Game::Render(RenderContext& rc)
{
	m_timerRender.Draw(rc);
	m_playerPosFontRender.Draw(rc);
}

void Game::InitSky()
{
	//現在の空を破棄。
	DeleteGO(m_skyCube);

	m_skyCube = NewGO<SkyCube>(0, "skycube");
	m_skyCube->SetType((EnSkyCubeType)m_skyCubeType);

	//環境光の計算のためのIBLテクスチャをセットする。
	//g_renderingEngine->SetAmbientByIBLTexture(m_skyCube->GetTextureFilePath(), 0.3f);
	g_renderingEngine->SetAmbientByIBLTexture(m_skyCube->GetTextureFilePath(), 1.3f);
}
