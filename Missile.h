#pragma once
#include "gameobject.h"

class Missile : public GameObject
{
private:
	Vector2D velocity;
	float timeSinceLaunch;
	Circle2D collisionShape;
	GameObject* pTarget;
	const GameObject* pLauncher; // only compared, never used to reach the launcher, as it may have been destroyed
	ObjectManager* om;
	void Explode();
public:
	static const int DAMAGE = 5; // enough to destroy any enemy in one hit, except the boss
	void Update(float frametime);
	Missile();
	void Initialise(Vector2D spawnPosition, GameObject* target, ObjectManager* pOM, SoundSystem* soundSys, const GameObject* launcher);
	bool CanHit(const GameObject& target) const;
	IShape2D& GetShape();
	void HandleCollision(GameObject& other);
};

//missile fired by enemies that chases the player and explodes on impact. it also destroys rocks and other enemies it runs into