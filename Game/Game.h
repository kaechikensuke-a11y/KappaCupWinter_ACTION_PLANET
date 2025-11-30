#pragma once

#include "Level3DRender/LevelRender.h"
#include "sound/SoundSource.h"

class Player;
class GameCamera;
class BackGround;
class Jumpitem;
class GoastEnemy;
class ClearStar;
class GameOver;
class HPBar;
class LifeManager;
//class Enemy2;
//class BossEnemy;

class Game : public IGameObject
{
public:
	Game();
	~Game();
	bool Start();
	void Update();
	void Render(RenderContext& rc);
	void InitSky();

	FontRender m_timerRender;
	FontRender m_playerPosFontRender;

	float m_timer = 180.0f;
    //float m_hp    = 3.0f;
	SkyCube* m_skyCube = nullptr; //スカイキューブ　（空の実装）
	int m_skyCubeType = enSkyCubeType_Night;
	
	

private:
	Player    * m_player;
	GameCamera* m_gamecamera;
	BackGround* m_background;
	Jumpitem  * m_jumpitem;
	GoastEnemy* m_goastenemy[10];
	ClearStar * m_clearstar;
	GameOver* m_gameover;
	HPBar* m_hpbar;
	LifeManager* m_lifemanager;
	SoundSource* bgm;
	//Enemy2* m_enemy2;
	//BossEnemy* m_bossenemy;
};

