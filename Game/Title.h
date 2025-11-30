#pragma once
#include "sound/SoundSource.h"
class Game;
class LifeManager;
class Title : public IGameObject
{
public:
	Title();
	~Title();

	void Update();
	void Render(RenderContext& rc);
	SpriteRender m_titleSpriteRender;
	Game* m_game;
	LifeManager* m_lifemanager;
	SoundSource* bgm;
};

