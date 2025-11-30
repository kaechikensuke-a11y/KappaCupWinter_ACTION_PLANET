#pragma once
class Player;
class Game;
class SecondGame;
class Jumpitem:public IGameObject
{
public:
	Jumpitem(){}
	~Jumpitem(){}

	bool Start();
	void Update();
	void Render(RenderContext& rc);
	void Move();
	void Rotation();

	ModelRender         m_JumpRender;
	Vector3             m_position;
	Quaternion          m_rotation;
	Player *            m_player;
	Game   *            m_game;
	SecondGame*         m_secondgame;
};
