#include "stdafx.h"
#include "FinalClear.h"
#include "GoalDoor.h"
#include "Title.h"
#include "LifeManager.h"

FinalClear::FinalClear()
{
	m_spriteRender.Init("Assets/Sprite/12.dds", 1920.0f, 1080.0f);
	m_lifemanager = FindGO<LifeManager>("lifemanager");
}

FinalClear::~FinalClear()
{

}

void FinalClear::Update()
{
	if (g_pad[0]->IsTrigger(enButtonA))
	{
		NewGO<Title>(0, "title");
		m_lifemanager->m_hp = 0.0f;
		DeleteGO(this);
	}
}

void FinalClear::Render(RenderContext& rc)
{
	m_spriteRender.Draw(rc);
}
