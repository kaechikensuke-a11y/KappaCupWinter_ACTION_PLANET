#include "stdafx.h"
#include "BackGround.h"

namespace
{
    const Vector3 SCALL = Vector3{ 5.1f,5.1f,5.1f };
    const Vector3 POSITION = Vector3{ -1000.0f,80.0f,1500.0f };
}
BackGround::BackGround()
{
  
    m_stageModelRender.Init("Assets/modelData/Stage.tkm");
    m_stageModelRender.SetPosition(POSITION);
    m_stageModelRender.SetScale(SCALL);
    m_stageModelRender.Update();
    m_stagePhysicsStaticObject.CreateFromModel(m_stageModelRender.GetModel(), m_stageModelRender.GetModel().GetWorldMatrix());
}

BackGround::~BackGround()
{

}

void BackGround::Render(RenderContext& rc)
{
    //ÉÇÉfÉãÇï`âÊÇ∑ÇÈÅB
 
    m_stageModelRender.Draw(rc);

}
