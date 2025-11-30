#pragma once
class Player;
class Game;
//class GameClear;

class ClearStar : public IGameObject
{
public:
	ClearStar(){}
	~ClearStar(){}

	bool Start();
	void Update();
	void Render(RenderContext& rc);
	void Move();
	void Rotation();
	void Clear();

	ModelRender m_keyModelRender;
	Quaternion  m_rotation;
	Vector3     m_position;
	Player *    m_player;
	Game *      m_game;

	//GameçÌèú
	bool isEnd = false;

	//GameClear*  m_gameClear;
};

