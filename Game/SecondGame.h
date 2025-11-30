#pragma once

class Player;
class GameCamera;
class SecondStage;
class GoastEnemy;
class Enemy2;
class HPBar;
class GameOver;
class SecondClear;

class SecondGame : public IGameObject
{
public:
	SecondGame();
	~SecondGame();

	bool Start();
	void Update();
	void Render(RenderContext& rc);

	float m_timerSecond = 180.0f;

private:
	FontRender   m_timerFontRender;
	FontRender   m_playerPosFontRender;
	GameCamera * m_gamecamera;
	SecondStage* m_secondstage;
	SecondClear* m_secondclear;
	GoastEnemy * m_goastenemy[20];
	GameOver   * m_gameover;
	Player     * m_player;
	Enemy2     * m_enemy2[19];
	HPBar      * m_hpbar;
};

