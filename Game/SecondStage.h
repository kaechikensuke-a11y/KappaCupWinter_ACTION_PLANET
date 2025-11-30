#pragma once
class SecondStage : public IGameObject
{
public:
	SecondStage();
	~SecondStage();

	void Update();
	void Render(RenderContext& rc);

	ModelRender m_secondStageModelRender;
	PhysicsStaticObject m_secondStagePhysicsStaticObject;
};

