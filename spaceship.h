#pragma once
#include "gameobject.h"
#include "MousePointer.h"
#include "ControlSettings.h"
#include "bullet.h"
#include "Explosion.h"

class Spaceship : public GameObject
{
private:
	Vector2D velocity;
	Vector2D speed;
	ObjectManager* pObjectManager;
	bool invincible;
	float invulTimer;
	bool phased;
	bool godMode; // takes no damage, toggled with F1 in debug builds
	float phaseTimer;
	float phaseCooldown;
	float shotTimer;
	float shotCooldown;
	float powerUpDuration;
	Circle2D collisionShape;
	MousePointer* pMP;
	const ControlSettings* pControls;
	float keyTurnSpeed; // how fast the arrow keys are turning the ship, in radians per second
	void AimWithMouse();
	void AimWithKeyboard(float frameTime);
	PictureIndex invulImage;
	PictureIndex plasmaImage;
public:
	void Update(float frametime);
	Spaceship();
	void Render() override;
	void Initialise(Vector2D spawnPosition, ObjectManager* pObjMan, SoundSystem* pSoundSystem, MousePointer* pMousePointer, const ControlSettings* pControlSettings);
	IShape2D& GetShape();
	void HandleCollision( GameObject& other );
	void Respawn();
	void PhaseShift();
};

// the player's ship