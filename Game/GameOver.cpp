#include "stdafx.h"
#include "GameOver.h"
#include "Title.h"
#include "LifeManager.h"

GameOver::GameOver()
{
	m_gameOver.Init("Assets/Sprite/GameOver.dds",1920.0f,1080.0f);
	m_lifemanager = FindGO<LifeManager>("lifemanager");
}

GameOver::~GameOver()
{

}

void GameOver::Update()
{
	if(g_pad[0]->IsTrigger(enButtonA))
	{
		NewGO<Title>(0, "title");
		m_lifemanager->m_hp = 0.0f;
		DeleteGO(this);
	}
}

void GameOver::Render(RenderContext& rc)
{
	m_gameOver.Draw(rc);
}