#include "Missile.h"
#include "Explosion.h"
#include "AngleUtils.h"
// missiles shot by enemies at the player
void Missile::Update(float frametime)
{
	timeSinceLaunch += frametime;

	// point to playership
	const float TURNRATE = 5.0f;
	Vector2D direction = pTarget->GetPosition() - position;
	float desiredAngle = direction.angle();

	angle = TurnTowards(angle, desiredAngle, TURNRATE * frametime);

	// move towards player
	velocity.setBearing(angle, 400);
	position += velocity * frametime;

	collisionShape.PlaceAt(position, 15);
}

Missile::Missile():GameObject(ObjectType::MISSILE)
{
	scale = 1.0f;
	transparency = 0.0f;
	isActive = true;
	LoadImage(L"assets/missile.bmp");
}

void Missile::Initialise(Vector2D spawnPosition, GameObject* target, ObjectManager* pOM, SoundSystem* soundSys, const GameObject* launcher)
{
	pLauncher = launcher;
	timeSinceLaunch = 0.0f;
	pTarget = target;
	position = spawnPosition;
	angle = (pTarget->GetPosition() - position).angle(); // launch facing the target
	om = pOM;
	p_soundSystem = soundSys;

}

IShape2D& Missile::GetShape()
{
	return collisionShape;
}

void Missile::HandleCollision(GameObject& other)
{
	if (other.GetType() == ObjectType::SPACESHIP) // deactive if touch spaceship (even if phased) - cause otherwise it looks strange
	{
		Deactivate();
	}

	if (other.GetType() == ObjectType::BULLET || other.GetType() == ObjectType::ROCK)  // explode if shot, or if it hits a rock
	{
		Explode();
	}

	if (other.GetType() == ObjectType::ENEMYSHIP && CanHit(other))
	{
		Explode();
	}
}

// Missiles start out overlapping the ship that fired them, so they ignore it until they have had time to fly clear
bool Missile::CanHit(const GameObject& target) const
{
	const float LAUNCH_SAFETY_TIME = 0.5f;
	return &target != pLauncher || timeSinceLaunch > LAUNCH_SAFETY_TIME;
}

void Missile::Explode()
{
	auto pExplosion = std::make_unique<Explosion>();
	pExplosion->Initialise(position, 5.0f, 6.0f, p_soundSystem, 1);
	if (om)
	{
		om->AddObject(std::move(pExplosion)); // hand over ownership
	}

	ObjectManager::Message m;
	m.type = EventType::ENEMY_DOWN;
	m.location = position;
	m.pSource = this;
	om->SendMsg(m);
	Deactivate();
}


