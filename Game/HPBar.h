#pragma once
#include "sound/SoundSource.h"
class Player;
class GoastEnemy;
class LifeManager;
class HPBar : public IGameObject
{
public:
	HPBar();
	~HPBar();

	bool Start();
	void Update();
	
	void Render(RenderContext& rc);


	SpriteRender m_rightHpSpriteRender;
	SpriteRender m_centerHpSpriteRender;
	SpriteRender m_leftHpSpriteRender;

	SpriteRender m_rightHalfSpriteRender;
	SpriteRender m_centerHalfSpriteRender;
	SpriteRender m_leftHalfSpriteRender;

	SpriteRender m_rightEmptyHpSpriteRender;
	SpriteRender m_centerEmptyHpSpriteRender;
	SpriteRender m_leftEmptyHpSpriteRender;


	bool m_isgameover = false;

	Player* m_player;
	GoastEnemy* m_goastEnemy;
	LifeManager* m_lifemanager;
	SoundSource* m_damageBGM;
};

