#include "stdafx.h"
#include "GameClear.h"
#include "ClearStar.h"
#include "SecondGame.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"

GameClear::GameClear()
{
	m_clearRender.Init("Assets/Sprite/GameClear.dds", 1920.0f, 1080.0f);
	g_soundEngine->ResistWaveFileBank(9, "Assets/sound/secondStage.wav");
	bgm = NewGO<SoundSource>(9);
	bgm->Init(9);
	bgm->Play(true);
}

GameClear::~GameClear()
{

}

void GameClear::Update()
{
	if (g_pad[0]->IsTrigger(enButtonA))
	{
		NewGO<SecondGame>(0, "secondgame");
		DeleteGO(this);
		DeleteGO(bgm);
	}
}

void GameClear::Render(RenderContext& rc)
{
	m_clearRender.Draw(rc);
}
