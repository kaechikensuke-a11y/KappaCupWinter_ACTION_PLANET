#include "stdafx.h"
#include "SecondGameClear.h"
#include "SecondClear.h"
#include "ThirdGame.h"

SecondGameClear::SecondGameClear()
{
	m_clearRender.Init("Assets/Sprite/GameClear2.dds", 1920.0f, 1080.0f);
}

SecondGameClear::~SecondGameClear()
{

}

void SecondGameClear::Update()
{
	if (g_pad[0]->IsTrigger(enButtonA))
	{
		NewGO<ThirdGame>(0, "thirdgame");
		DeleteGO(this);
	}
}

void SecondGameClear::Render(RenderContext& rc)
{
	m_clearRender.Draw(rc);
}
