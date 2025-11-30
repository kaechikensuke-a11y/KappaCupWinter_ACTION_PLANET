#pragma once
class Player;
class SecondGame;

class SecondClear : public IGameObject
{
public:
	SecondClear(){}
	~SecondClear(){}

	bool Start();
	void Rotation();
	void Update();
	void Clear();
	void Move();
	void Render(RenderContext& rc);

	bool isEnd = false;

	ModelRender      m_secondKeyModelRender;
	Quaternion       m_rotation;
	Vector3          m_position;
	SecondGame*      m_secondgame;
	Player*          m_player;

	
	
};

