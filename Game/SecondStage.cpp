#include "stdafx.h"
#include "SecondStage.h"
namespace
{
	const Vector3 FIRST = Vector3{ 500.0f,-100.0f,-600.0f };
	const Vector3 SCALL = Vector3{ 15.0f,15.0f,15.0f };
}
SecondStage::SecondStage()
{
	m_secondStageModelRender.Init("Assets/modelData/StageSecond.tkm");
	m_secondStageModelRender.SetPosition(FIRST);
	m_secondStageModelRender.SetScale(SCALL);
	m_secondStageModelRender.Update();
	m_secondStagePhysicsStaticObject.CreateFromModel(m_secondStageModelRender.GetModel(), m_secondStageModelRender.GetModel().GetWorldMatrix());
}

SecondStage::~SecondStage()
{

}

void SecondStage::Update()
{

}

void SecondStage::Render(RenderContext& rc)
{
	m_secondStageModelRender.Draw(rc);
}