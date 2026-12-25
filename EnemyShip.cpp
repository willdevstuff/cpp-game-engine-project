#include "EnemyShip.h"
#include "Missile.h"
#include "AngleUtils.h"

void EnemyShip::Update(float frametime)
{
	if (p_PlayerShip != NULL)
	{
		shotTimer -= frametime;  // shot cooldown, in seconds
		bonusShotTimer -= frametime;
		collisionShape.PlaceAt(position, 30);

		/////////////////////////// point to player
		const float TURNRATE = 5.0f;  
		Vector2D direction = p_PlayerShip->GetPosition() - position;
		float desiredAngle = direction.angle();

		angle = TurnTowards(angle, desiredAngle, TURNRATE * frametime);


		if (shotTimer <= 0 && m_shipLevel == 1) // handle shooting for type 1 ships (bullet turrets)
		{
			p_soundSystem->PlayShot();
			Bullet* pBullet = new Bullet();
			Vector2D vel;
			vel.setBearing(angle, 400.0f);
			pBullet->Initialise(position + vel * 0.1, angle, ObjectType::ENEMYBULLET); // adjust the '0.1' value higher to spawn further away from ship. vice versa.
			pObjectManager->AddObject(pBullet);
			shotTimer = shotCooldown;
		}

		if (shotTimer <= 0 && m_shipLevel == 2) // handle shooting for type 2 ships (missile launchers)
		{
			p_soundSystem->PlayMissileLaunch();  // missle shoot SFX
			Missile* pMissile = new Missile();
			Vector2D vel;
			vel.setBearing(angle, 400.0f);
			pMissile->Initialise(position + vel * 0.1, p_PlayerShip, pObjectManager, p_soundSystem, this); // adjust the '0.1' value higher to spawn further away from ship. vice versa.
			pObjectManager->AddObject(pMissile);
			shotTimer = shotCooldown;
		}

		if (bonusShotTimer <= 0 && m_shipLevel == 3) // handle shooting missiles for boss ship
		{
			p_soundSystem->PlayMissileLaunch();
			Missile* pMissile = new Missile();
			Vector2D vel;
			vel.setBearing(angle, 400.0f);
			pMissile->Initialise(position + vel * 0.1, p_PlayerShip, pObjectManager, p_soundSystem, this); // adjust the '0.1' value higher to spawn further away from ship. vice versa.
			pObjectManager->AddObject(pMissile);
			bonusShotTimer = bonusShotCooldown;
		}

		if (shotTimer <= 0 && m_shipLevel == 3) // handle shooting bullets for boss ship 
		{
			p_soundSystem->PlayShot();
			Bullet* pBullet = new Bullet();
			Vector2D vel;
			vel.setBearing(angle, 400.0f);
			pBullet->Initialise(position + vel * 0.1, angle, ObjectType::ENEMYBULLET); // adjust the '0.1' value higher to spawn further away from ship. vice versa.
			pObjectManager->AddObject(pBullet);
			shotTimer = shotCooldown;
		}


		if (health <= 0) // die if at 0 health
		{
			Explosion* pExplosion = new Explosion();
			pExplosion->Initialise(position, 5.0f, 6.0f, p_soundSystem, 1);
			if (pObjectManager)
			{
				pObjectManager->AddObject(pExplosion);
			}

			ObjectManager::Message m;
			m.type = EventType::ENEMY_DOWN;
			m.location = position;
			m.pSource = this;
			pObjectManager->SendMsg(m);
			Deactivate();
		}
	}
}

EnemyShip::EnemyShip(int shipLevel):GameObject(ObjectType::ENEMYSHIP)
{
	scale = 1.0f;
	angle = 0.0f;
	transparency = 0.0f;
	m_shipLevel = shipLevel;
	shotTimer = 0.0f; // ready to fire as soon as it spawns
	bonusShotTimer = 0.0f;
	bonusShotCooldown = 0.0f; // only the boss uses this, and sets it below

	// pass in the ship type ranging from 1,2,3 and set image/health etc accordingly 
	switch (m_shipLevel)
	{
	case 1:
		health = 2;
		shotCooldown = 0.33f;
		LoadImage(L"assets/turret.bmp");
		break;
	case 2:
		health = 3;
		shotCooldown = 8.3f;
		scale = 0.75;
		LoadImage(L"assets/harrasser.bmp");
		break;
	case 3:
		LoadImage(L"assets/boss.bmp");
		health = 25;
		shotCooldown = 0.166f;
		bonusShotCooldown = 5.0f;
		break;
	}

}

void EnemyShip::Initialise(Vector2D spawnPosition, ObjectManager* pObjMan, SoundSystem* pSoundSystem, Spaceship* pPlayerShip)
{
	pObjectManager = pObjMan;
	p_PlayerShip = pPlayerShip;
	position = spawnPosition;
	p_soundSystem = pSoundSystem;
	isActive = true;
}

IShape2D& EnemyShip::GetShape()
{
	return collisionShape;
}

void EnemyShip::HandleCollision(GameObject& other)
{
	if (other.GetType() == ObjectType::BULLET)
	{
		--health;
		p_soundSystem->PlayGetHit();
	}

	// enemies can be hit by each other's missiles, or by their own if the player leads one back to them
	if (other.GetType() == ObjectType::MISSILE && static_cast<Missile&>(other).CanHit(*this))
	{
		health -= Missile::DAMAGE;
		p_soundSystem->PlayGetHit();
	}
}
