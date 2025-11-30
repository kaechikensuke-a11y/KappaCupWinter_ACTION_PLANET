#pragma once
class HPBar;
class Player;

class LifeManager : public IGameObject
{
public:
	LifeManager();
	~LifeManager();

	void Update();

	float m_hp = 0.0f;

};

