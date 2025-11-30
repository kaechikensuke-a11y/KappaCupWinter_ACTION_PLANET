#pragma once
class ThirdStage : public IGameObject
{
public:
	ThirdStage();
	~ThirdStage();

	void Render(RenderContext& rc);

	ModelRender m_thirdStageModelRender;
	PhysicsStaticObject m_thirdStagePhysicsStaticObject;
};

