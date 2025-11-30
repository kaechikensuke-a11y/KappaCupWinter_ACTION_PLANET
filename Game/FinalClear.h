#pragma once
class LifeManager;
class FinalClear : public IGameObject
{
public:
	FinalClear();
	~FinalClear();

	void Update();
	void Render(RenderContext& rc);

	
	SpriteRender m_spriteRender;
	LifeManager* m_lifemanager;


};

