#include "stdafx.h"
#include "Title.h"
#include "Game.h"
#include "LifeManager.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"

Title::Title()
{
	m_titleSpriteRender.Init("Assets/Sprite/Test.dds",1920.0f,1080.0f);
	g_soundEngine->ResistWaveFileBank(0, "Assets/sound/title.wav");
	g_soundEngine->ResistWaveFileBank(1, "Assets/sound/titlePush.wav");
	bgm = NewGO<SoundSource>(0);
	bgm->Init(0);
	bgm->Play(true);
}

Title::~Title()
{

}

void Title::Update()
{
	if (g_pad[0]->IsTrigger(enButtonA))
	{
		SoundSource* se = NewGO<SoundSource>(1);
		se->Init(1);
		se->Play(false);
		NewGO<Game>(0, "game");
		DeleteGO(this);
		DeleteGO(bgm);
	}
}

void Title::Render(RenderContext& rc)
{
	m_titleSpriteRender.Draw(rc);
}
