#include "stdafx.h"
#include "HPBar.h"
#include "Game.h"
#include "Player.h"
#include "GoastEnemy.h"
#include "LifeManager.h"

namespace
{
	const int hpPos = 3;
	const Vector3 RIGHTPOSITION  = { -640.0f,500.0f,0.0f };
	const Vector3 CENTERPOSITION = { -740.0f,500.0f,0.0f };
	const Vector3 LEFTPOSITION   = { -840.0f,500.0f,0.0f };
}

HPBar::HPBar()
{
	//Start();
	g_soundEngine->ResistWaveFileBank(1, "Assets/sound/damage.wav");
}

HPBar::~HPBar()
{

}

void HPBar::Update()
{
	if (m_lifemanager->m_hp <= 0.0f)
	{
		m_isgameover = false;
	}
}

bool HPBar::Start()
{
	m_lifemanager = FindGO<LifeManager>("lifemanager");
	//‰E‘¤‚ÌHP‚Ìˆ—
	for (int i = 0; i < hpPos; i++)
	{
		m_rightHpSpriteRender.Init("Assets/Sprite/heart.dds", 120.0f, 160.0f);
		m_rightHpSpriteRender.SetPosition(RIGHTPOSITION);

		m_rightHalfSpriteRender.Init("Assets/Sprite/halfheart.dds", 120.0f, 160.0f);
		m_rightHalfSpriteRender.SetPosition(RIGHTPOSITION);

		m_rightEmptyHpSpriteRender.Init("Assets/Sprite/nothingheart.dds", 120.0f, 160.0f);
		m_rightEmptyHpSpriteRender.SetPosition(RIGHTPOSITION);

		m_rightHpSpriteRender.Update();
		m_rightHalfSpriteRender.Update();
		m_rightEmptyHpSpriteRender.Update();
	}

	for (int i = 0; i < hpPos; i++)
	{
		m_centerHpSpriteRender.Init("Assets/Sprite/heart.dds", 120.0f, 160.0f);
		m_centerHpSpriteRender.SetPosition(CENTERPOSITION);
		  
		m_centerHalfSpriteRender.Init("Assets/Sprite/halfheart.dds", 120.0f, 160.0f);
		m_centerHalfSpriteRender.SetPosition(CENTERPOSITION);
		 
		m_centerEmptyHpSpriteRender.Init("Assets/Sprite/nothingheart.dds", 120.0f, 160.0f);
		m_centerEmptyHpSpriteRender.SetPosition(CENTERPOSITION);
		  
		m_centerHpSpriteRender.Update();
		m_centerHalfSpriteRender.Update();
		m_centerEmptyHpSpriteRender.Update();
	}

	for (int i = 0; i < hpPos; i++)
	{
		m_leftHpSpriteRender.Init("Assets/Sprite/heart.dds", 120.0f, 160.0f);
		m_leftHpSpriteRender.SetPosition(LEFTPOSITION);
		  
		m_leftHalfSpriteRender.Init("Assets/Sprite/halfheart.dds", 120.0f, 160.0f);
		m_leftHalfSpriteRender.SetPosition(LEFTPOSITION);
		  
		m_leftEmptyHpSpriteRender.Init("Assets/Sprite/nothingheart.dds", 120.0f, 160.0f);
		m_leftEmptyHpSpriteRender.SetPosition(LEFTPOSITION);
		  
		m_leftHpSpriteRender.Update();
		m_leftHalfSpriteRender.Update();
		m_leftEmptyHpSpriteRender.Update();
	}

	float m_sound = m_lifemanager->m_hp;

	m_goastEnemy = FindGO<GoastEnemy>("goastenemy");
	
	return true;
}
void HPBar::Render(RenderContext& rc)
{
	float m_hpdraw = m_lifemanager->m_hp;
	for(int i = 0; i < hpPos; i++)
	{
		if (m_hpdraw <= 0.0f)
		{
			m_rightHpSpriteRender.Draw(rc);
			m_centerHpSpriteRender.Draw(rc);
			m_leftHpSpriteRender.Draw(rc);
		}
		else if(m_hpdraw <= 0.5f)
		{
			m_rightHalfSpriteRender.Draw(rc);
			m_centerHpSpriteRender.Draw(rc);
			m_leftHpSpriteRender.Draw(rc);
		}
		else if(m_hpdraw <= 1.0f)
		{
			m_rightEmptyHpSpriteRender.Draw(rc);
			m_centerHpSpriteRender.Draw(rc);
			m_leftHpSpriteRender.Draw(rc);
		}
		else if (m_hpdraw <= 1.5f)
		{
			m_rightEmptyHpSpriteRender.Draw(rc);
			m_centerHalfSpriteRender.Draw(rc);
			m_leftHpSpriteRender.Draw(rc);
		}
		else if (m_hpdraw <= 2.0f)
		{
			m_rightEmptyHpSpriteRender.Draw(rc);
			m_centerEmptyHpSpriteRender.Draw(rc);
			m_leftHpSpriteRender.Draw(rc);
		}
		else if (m_hpdraw <= 2.5f)
		{
			m_rightEmptyHpSpriteRender.Draw(rc);
			m_centerEmptyHpSpriteRender.Draw(rc);
			m_leftHalfSpriteRender.Draw(rc);
		}
		else
		{
			m_rightEmptyHpSpriteRender.Draw(rc);
			m_centerEmptyHpSpriteRender.Draw(rc);
			m_leftEmptyHpSpriteRender.Draw(rc);
			m_isgameover = true;
		}
		
	}
}

