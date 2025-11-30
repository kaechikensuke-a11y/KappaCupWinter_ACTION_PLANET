#include "stdafx.h"
#include "BossEnemy.h"
#include "Player.h"
#include "HPBar.h"
#include "LifeManager.h"
#include "GoastEnemy.h"
#include "Enemy2.h"
#include "GoalDoor.h"
namespace
{
	const Vector3 SCALE = { 15.0f,15.0f,15.0f };
	const Vector3 FIRSTPOS  = {    8.0f,-227.3f, 1009.0f };
	const Vector3 SECONDPOS = {-1097.9f,-227.3f,   11.2f };
	const Vector3 THIRDPOS  = {   20.0f,-227.3f,-1076.0f };
	const Vector3 FOURPOS   = { 1110.3f,-227.3f,   15.7f };
	const Vector3 DAMEGESCALE = { 15.0f,2.0f,15.0f };

}

BossEnemy::~BossEnemy()
{
	/*if (m_enemy2 != nullptr)
	{
		DeleteGO(m_enemy2);
	}
	if (m_goastenemy != nullptr)
	{
		DeleteGO(m_goastenemy);
	}*/
	//auto* enemy2 = FindGOs<Enemy2>("enemy2");
	auto enemyList = FindGOs<Enemy2>("enemy2");
	for (auto* e : enemyList)
	{
		DeleteGO(e);
	}

	auto goastList = FindGOs<GoastEnemy>("goastenemy");
	for (auto* g : goastList)
	{
		DeleteGO(g);
	}
	//DeleteGO(m_enemy2);
	//DeleteGO(m_goastenemy);
}
bool BossEnemy::Start()
{
	m_hpbar = FindGO<HPBar>("hpbar");
	m_lifemanager = FindGO<LifeManager>("lifemanager");



	m_bossModelRender.Init("Assets/modelData/Boss.tkm");

	m_bossModelRender.SetScale(SCALE);
	m_player = FindGO<Player>("player"); //プレイヤーを見つける
	m_sphereCollider.Create(0.5f); //スフィアコライダーを初期化
	m_characterController.Init(70.0f, 450.0f,m_position);
	m_characterController.SetPosition(Vector3{ m_position.x, m_position.y + 100.0f, m_position.z });
	m_deadObject.CreateSphere(nsK2EngineLow::Vector3(0.0f, 0.0f, 0.0f) + m_position,//敵のポジションに代入する
		Quaternion::Identity, 60.0f//このコードはプレイヤーが上から踏めるようにするコード
	);
	m_attackObject.CreateCapsule(nsK2EngineLow::Vector3{0.0f, 0.0f, 0.0f} + m_position,//衝突するとプレイヤーのHPが減る
		Quaternion::Identity, 52.0f, 125.0f);
	//m_attackObject.SetPosition(Vector3{ m_position.x, m_position.y + 100.0f, m_position.z });
	m_spawn = m_spawnInterval;//初期化する
	m_teleport = m_teleportinterval;
	return true;

}

void BossEnemy::Update()
{
	GetWall(m_player);
	Rotation();
	SearchPlayer();
	FindPlayer();
	Invincible();
	//Damage();
	m_attackObject.SetPosition(Vector3{ m_position.x, m_position.y + 120.0f, m_position.z });
	m_deadObject.SetPosition(Vector3{ m_position.x,m_position.y + 570.0f,m_position.z });
	m_bossModelRender.Update();

	m_spawn -= g_gameTime->GetFrameDeltaTime();//スポーン時間を減算する
	m_teleport -= g_gameTime->GetFrameDeltaTime();
	/** もし、スポーン時間が0になったら */
	if (m_spawn <= 0.0f)
	{
		/** spawnの管理のif文 */
		if (m_isspawn == true)
		{
			//ボスの前方向を取得する
			Vector3 forward = Vector3::AxisZ;
			//回転の値を位置に変換することで、常に前方向を見る
			m_rotation.Apply(forward);
			//方向を正規化する
			forward.Normalize();

			//ボスの周りに敵が召喚される
			Vector3 spawnPos = m_position + Vector3{0.0f, 100.0f, 0.0f} + forward * 400.0f;
			m_enemy2 = NewGO<Enemy2>(0, "enemy2");
			m_enemy2->SetPosition(spawnPos);
			m_isspawn = false;//交互に敵が召喚される
			m_spawn = m_spawnInterval;
		}
		else if (m_isspawn == false)
		{
			//ボスの前方向を取得する
			Vector3 forward = Vector3::AxisZ;
			//回転の値を位置に変換することで、常に前方向を見る
			m_rotation.Apply(forward);
			//方向を正規化する
			forward.Normalize();
			Vector3 spawnPos = Vector3{m_position.x,m_position.y + 100.0f,m_position.z} + forward * 400.0f;
			m_goastenemy = NewGO<GoastEnemy>(0, "goastenemy");
			m_goastenemy->SetPosition(spawnPos);
			m_isspawn = true;//交互に敵が召喚される
			m_spawn = m_spawnInterval;
		}
	}

	if (m_teleport <= 0.0f)
	{
		m_teleportCount++;
		m_teleport = m_teleportinterval;
	}

	/** 踏むごとに敵がテレポートするスイッチ文 */
	switch (m_teleportCount)
	{
	case 1:
		//m_bossModelRender.SetPosition(FIRSTPOS);
		m_position = FIRSTPOS;
		m_characterController.SetPosition(m_position);
		m_bossModelRender.SetPosition(m_position);

		break;
	case 2:
		//m_bossModelRender.SetPosition(SECONDPOS);
		m_position = SECONDPOS;
		m_characterController.SetPosition(m_position);
		m_bossModelRender.SetPosition(m_position);
		break;
	case 3:
		m_position = THIRDPOS;
		m_characterController.SetPosition(m_position);
		m_bossModelRender.SetPosition(m_position);
		break;
	case 4:
		m_position = FOURPOS;
		m_characterController.SetPosition(m_position);
		m_bossModelRender.SetPosition(m_position);
		m_teleportCount = 0;
		break;

	default:
		break;
	}

	m_bossModelRender.SetPosition(m_position);
}

void BossEnemy::GetWall(Player* m_player)
{
	if (m_player == nullptr)
	{
		return;
	}

	PhysicsWorld::GetInstance()->ContactTest(m_player->GetCharacterController(), [&](const btCollisionObject& contactObject)
	{
		if (m_deadObject.IsSelf(contactObject))//IsSelfとは接触のことでそれが何と接触したかを判定するコード
		{
			if (!m_isinvincible)
			{
				m_isinvincible = true;
				m_deathtimer = 5.0f;
				m_jumpCount++;
			}
			
			
			if (m_jumpCount == 1)
			{
				m_player->Jump();
				m_teleportCount++;
				m_teleport = m_teleportinterval;
			}
			else if (m_jumpCount == 2)
			{
				m_player->Jump();
				m_teleportCount++;
				m_teleport = m_teleportinterval;
			}
			else if (m_jumpCount == 3)
			{
				m_player->Jump();
				m_isdead = true;
			}
		}
		//プレイヤーに攻撃する処理
		if (m_attackObject.IsSelf(contactObject))
		{
			if (m_player->m_isinvincible == true)
			{
				return;
			}
			m_lifemanager->m_hp += 1.0f;
			m_player->m_isinvincible = true;
		}
	});
}

void BossEnemy::Invincible()
{
	if (m_isinvincible == false)
	{
		return;
	}
	m_deathtimer -= g_gameTime->GetFrameDeltaTime();
	if (m_deathtimer <= 0.0f)
	{
		m_isinvincible = false;
		m_deathtimer = 5.0f;
	}
}

void BossEnemy::Rotation()
{
	if (m_player == nullptr)
	{
		return;
	}

	m_rotation.AddRotationDegY(20.0f);
	m_bossModelRender.SetRotation(m_rotation);
	//現在のプレイヤーの位置からエネミーのポジションをマイナスする。
	Vector3 diff = m_player->GetPosition() - m_position;
}

void BossEnemy::FindPlayer()
{
	if (fabsf(m_moveSpeed.x) >= 0.001f or fabsf(m_moveSpeed.z) >= 0.001f)//fabsは絶対値のことでマイナスの値を排除するもの
	{
		m_rotation.SetRotationYFromDirectionXZ(m_moveSpeed);//プレイヤーに向かって回転しながら進んでいく
		m_bossModelRender.SetRotation(m_rotation);

	}
	m_moveSpeed = Vector3{ 0.0f,0.0f,0.0f };
	if (m_player == nullptr)
	{
		return;
	}

	if (m_isSearchPlayer == true)
	{
		Vector3 playerPos = m_player->GetPosition();//プレイヤーの座標をエネミーに渡す処理

		Vector3 diff = playerPos - m_position;//プレイヤーの座標からエネミーの座標を引く

		diff.y = 0.0f;//これを行うことでプレイヤーが上にいても追いかけてこない

		float distance = diff.Length();//ベクトルの距離計算

		diff.Normalize();//ベクトルを正規化

		float playerTarget = 10.0f;//追跡速度

		m_moveSpeed = diff * playerTarget;//方向＊速さ＝移動ベクトル

	}
	m_position = m_characterController.Execute(m_moveSpeed, 1.0f / 60.0f);//敵がプレイヤーを見つけたら追いかける動きが滑らかになる
	m_bossModelRender.SetPosition(m_position);
	m_deadObject.SetPosition(Vector3(0.0f, 77.0f, 0.0f) + m_position);//敵にゴーストオブジェクトを付ける
	m_attackObject.SetPosition(Vector3(0.0f, 0.0f, 0.0f) + m_position);//敵に攻撃するオブジェクト
}

//新しい構造体を定義して継承している。 btCollisionWorldは衝突判定を行う ConvexResultCallbackはぶつかったときの処理。
struct SweepResultWall : public btCollisionWorld::ConvexResultCallback
{
	bool isHit = false; //オブジェクトが衝突したかどうかを判定する。

	//virtualとは仮想関数を定義するもの
	virtual btScalar	addSingleResult(btCollisionWorld::LocalConvexResult& convexResult, bool normalInWorldSpace)
	{
		//ぶつかったオブジェクトが壁じゃなかったら処理を終了する
		if (convexResult.m_hitCollisionObject->getUserIndex() != enCollisionAttr_Wall)
		{
			return 0.0f;
		}

		//壁とぶつかったらフラグをtrueにする。
		isHit = true;
		return 0.0f;
	}
};

void BossEnemy::SearchPlayer()
{
	if (m_player == nullptr)
	{
		return;
	}
	m_isSearchPlayer = false;

	m_forward = Vector3::AxisZ; //Axisとは軸のこと
	m_rotation.Apply(m_forward);//回転を適用して新しい方向を得る

	Vector3 playerPosition = m_player->GetPosition(); //プレイヤーのポジションを定義する
	Vector3 diff = playerPosition - m_position; //プレイヤーのポジションと敵のポジションを比較する。
	float distance = diff.Length();

	diff.Normalize();//Normalizeを使ってどんな方向でも移動速度が一定になる
	float angle = acosf(diff.Dot(m_forward));//acosfを使って敵がどこを見ているか判定する
	if (Math::PI * 1.25f <= fabsf(angle))//プレイヤーが視界外だったら。　ここでのPIは円周率のことを示しており、Mathは数学関数で主に使われる
	{
		return;//プレイヤーはみつかっていない
	}

	btTransform start, end; //位置と回転を表す変数startとend
	start.setIdentity();
	end.setIdentity();

	start.setOrigin(btVector3(m_position.x, m_position.y + 60.0f, m_position.z));//敵の視点が目と同じ視線になってプレイヤーを探す
	end.setOrigin(btVector3(playerPosition.x, playerPosition.y + 70.0f, playerPosition.z));//プレイヤーも目の高さに設定する

	SweepResultWall callback;//エネミーとプレイヤーの間に壁があるかどうか調べる

	//敵がプレイヤーを視認できるかどうかを判定する。
	PhysicsWorld::GetInstance()->ConvexSweepTest((const btConvexShape*)m_sphereCollider.GetBody(), start, end, callback);

	//壁と衝突した。
	if (callback.isHit == true)
	{
		return;//プレイヤーは見つかっていない。
	}

	m_isSearchPlayer = true; //壁にぶつからずプレイヤーを見つけたらフラグをtrueにする。
}

void BossEnemy::Render(RenderContext& rc)
{
	if (m_isinvincible == true)
	{
		float blink = 0.2;
		if (fmod(m_deathtimer, blink * 2) < blink)
		{
			return;
		}
	}
	
		m_bossModelRender.Draw(rc);
}