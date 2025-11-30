#pragma once
class LifeManager;
class GameOver : public IGameObject
{
public:
	GameOver();
	~GameOver();

	void Update();
	void Render(RenderContext& rc);

	SpriteRender m_gameOver;
	LifeManager* m_lifemanager;
};

