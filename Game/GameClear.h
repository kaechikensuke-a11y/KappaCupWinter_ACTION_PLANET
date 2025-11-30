#pragma once
#include "sound/SoundSource.h"
class GameClear : public IGameObject
{
public:
	GameClear();
	~GameClear();

	void Render(RenderContext& rc);
	void Update();

	SpriteRender m_clearRender;
	SoundSource* bgm;
};

