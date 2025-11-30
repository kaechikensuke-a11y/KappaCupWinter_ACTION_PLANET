#include "stdafx.h"
#include "ThirdStage.h"
namespace
{
	const Vector3 FIRSTPOS = Vector3{ 0.0f,-150.0f,0.0f };
	const Vector3 SCALL = Vector3{ 10.0f,10.0f,10.0f };
}

ThirdStage::ThirdStage()
{
	m_thirdStageModelRender.Init("Assets/modelData/thirdStage.tkm");
	m_thirdStageModelRender.SetPosition(FIRSTPOS);
	m_thirdStageModelRender.SetScale(SCALL);
	m_thirdStageModelRender.Update();
	m_thirdStagePhysicsStaticObject.CreateFromModel(m_thirdStageModelRender.GetModel(), m_thirdStageModelRender.GetModel().GetWorldMatrix());
}

ThirdStage::~ThirdStage()
{

}

void ThirdStage::Render(RenderContext& rc)
{
	m_thirdStageModelRender.Draw(rc);
}