#pragma once
#include "mydrawengine.h"
#include "ObjectManager.h"
#include "SoundSystem.h"
class Spaceship;
enum class ObjectType;
struct ControlSettings;

// Level Manager. Handles player stats, drawing info to screen, spawning enemies for each level, and other events.
// It is used by gamecode to make the game work.
class LevelManager
{
private:
	int levelNumber;
	int score;
	float endLevelTimer;
	int numEnemies;
	int playerLives;
	float m_shakeTime; // seconds of screen shake left
	PictureIndex shipImage;
	ObjectManager* m_objManager;
	SoundSystem* m_soundSystem;
	Spaceship* pship;
	bool isOver;

	// helpers for StartLevel
	Vector2D RandomPosition() const;
	void SpawnRocks(int count);
	void SpawnEnemy(int shipLevel, Vector2D position);
	void SpawnEnemies(int shipLevel, int count);
	void SpawnPowerUp(ObjectType type);
public:
	void StartLevel();
	void SetUp(ObjectManager* pObjManager, SoundSystem* pSoundSystem, const ControlSettings* pControls);
	void Render();
	void Update(float frameTime);
	void AddScore(int scoreGained);
	void EnemyDead();
	void PlayerDead();
	void HandleMessage(ObjectManager::Message msg);
	void GameOver();
};