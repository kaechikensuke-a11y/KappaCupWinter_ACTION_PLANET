#pragma once
class SecondGameClear : public IGameObject
{
public:
	SecondGameClear();
	~SecondGameClear();

	void Update();
	void Render(RenderContext& rc);

	SpriteRender m_clearRender;
};

