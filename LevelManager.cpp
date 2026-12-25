#include "LevelManager.h"
#include "ObjectManager.h"
#include "rock.h"
#include "PowerUp.h"
#include "spaceship.h"
#include "MousePointer.h"
#include "EnemyShip.h"
#include "Missile.h"
#include "ScreenLayout.h"

const float SHAKE_PER_EXPLOSION = 0.67f; // seconds of screen shake each explosion adds

// enemy ship levels, see the EnemyShip constructor for what each one does
const int TURRET = 1;
const int LAUNCHER = 2;
const int BOSS = 3;

// Level Manager. Handles player stats, drawing info to screen, spawning enemies for each level, and other events

void LevelManager::SetUp(ObjectManager* pObjManager, SoundSystem* pSoundSystem, const ControlSettings* pControls)
{
	shipImage = MyDrawEngine::GetInstance()->LoadPicture(L"assets/ship.bmp");
	playerLives = 4;
	score = 0;
	endLevelTimer = 5.0f;
	m_objManager = pObjManager;
	m_soundSystem = pSoundSystem;
	levelNumber = 0;
	m_shakeTime = 0.0f;
	isOver = false;

	m_soundSystem->SetEngineVolume(1); // its quite loud otherwise

	auto pNewPointer = std::make_unique<MousePointer>();
	MousePointer* pMousePointer = pNewPointer.get(); // the ship needs this after we hand it over
	pMousePointer->Initialise(pControls);
	m_objManager->AddObject(std::move(pNewPointer));

	auto pNewShip = std::make_unique<Spaceship>();
	pship = pNewShip.get(); // enemies use this to find the player
	pship->Initialise(Vector2D(0, 0), m_objManager, m_soundSystem, pMousePointer, pControls);
	m_objManager->AddObject(std::move(pNewShip));
}
void LevelManager::StartLevel() 
{
	isOver = false;
	levelNumber++;
	numEnemies = 0; // SpawnEnemy counts them back up

	switch (levelNumber)
	{
	case 1: // rocks and turrets
		SpawnRocks(20);
		SpawnEnemies(TURRET, 6);
		break;

	case 2: // turrets backed up by missile launchers
		SpawnEnemies(LAUNCHER, 4);
		SpawnEnemies(TURRET, 4);
		break;

	case 3: // the boss, just above the centre of the screen
		SpawnEnemy(BOSS, Vector2D(0, 100));
		break;
	}

	// every level has one of each powerup to find
	SpawnPowerUp(ObjectType::POWERUP_ATK);
	SpawnPowerUp(ObjectType::POWERUP_LIFE);
}

// Picks a random point anywhere on the screen, where (0, 0) is the centre
Vector2D LevelManager::RandomPosition() const
{
	int screenWidth = static_cast<int>(MyDrawEngine::GetInstance()->GetViewport().GetBottomRight().XValue);
	int screenHeight = static_cast<int>(MyDrawEngine::GetInstance()->GetViewport().GetTopRight().YValue);

	int x = rand() % (screenWidth * 2) - screenWidth;
	int y = rand() % (screenHeight * 2) - screenHeight;
	return Vector2D(static_cast<float>(x), static_cast<float>(y));
}

void LevelManager::SpawnRocks(int count)
{
	for (int i = 0; i < count; i++)
	{
		Vector2D position = RandomPosition();
		auto pRock = std::make_unique<Rock>();
		pRock->Initialise(position, m_objManager, m_soundSystem, 1.0f);
		m_objManager->AddObject(std::move(pRock)); // hand over ownership
	}
}

void LevelManager::SpawnEnemy(int shipLevel, Vector2D position)
{
	auto pEnemy = std::make_unique<EnemyShip>(shipLevel);
	pEnemy->Initialise(position, m_objManager, m_soundSystem, pship);
	m_objManager->AddObject(std::move(pEnemy)); // hand over ownership
	numEnemies++;
}

void LevelManager::SpawnEnemies(int shipLevel, int count)
{
	for (int i = 0; i < count; i++)
	{
		SpawnEnemy(shipLevel, RandomPosition());
	}
}

void LevelManager::SpawnPowerUp(ObjectType type)
{
	Vector2D position = RandomPosition();
	auto pPowerUp = std::make_unique<PowerUp>();
	pPowerUp->Initialise(position, m_objManager, m_soundSystem, type);
	m_objManager->AddObject(std::move(pPowerUp)); // hand over ownership
}

void LevelManager::Render()
{
	if (!isOver) // if game is active, draw some info to the the player
	{
		MyDrawEngine* pDraw = MyDrawEngine::GetInstance();
		const int screenHeight = pDraw->GetScreenHeight();

		pDraw->WriteText(20, 50, L"Level ", MyDrawEngine::GREEN);
		pDraw->WriteInt(20, 120, levelNumber, MyDrawEngine::GREEN);

		pDraw->WriteText(20, ScaleY(400, screenHeight), L"Score ", MyDrawEngine::GREEN);
		pDraw->WriteInt(20, ScaleY(470, screenHeight), score, MyDrawEngine::GREEN);

		pDraw->WriteText(20, ScaleY(600, screenHeight), L"Time ", MyDrawEngine::GREEN);
		pDraw->WriteInt(20, ScaleY(670, screenHeight), endLevelTimer, MyDrawEngine::GREEN);

		pDraw->WriteText(20, ScaleY(700, screenHeight), L"Enemies ", MyDrawEngine::GREEN);
		pDraw->WriteInt(20, ScaleY(770, screenHeight), numEnemies, MyDrawEngine::GREEN);

		for (int i = 0; i < playerLives; i++) // show loves
		{
			pDraw->DrawAt(Vector2D(700 + 80 * i, -900), shipImage);
		}
	}
}

void LevelManager::EnemyDead()
{
	numEnemies--;
	AddScore(50);

	if (numEnemies == 0 && levelNumber == 3) // if last enemy, and last level, you win
	{
		ObjectManager::Message gameWonMsg;
		gameWonMsg.type = EventType::GAME_WON;
		m_objManager->SendMsg(gameWonMsg);
		isOver = true;
		levelNumber = 0;
		m_soundSystem->StopEngineSound();
	}
}

void LevelManager::PlayerDead()
{
	playerLives--;
	m_shakeTime += SHAKE_PER_EXPLOSION;
}



void LevelManager::HandleMessage(ObjectManager::Message msg)
{
	if (msg.type == EventType::ROCK_DESTROYED)  // score for destroying rocks
	{
		AddScore(50);
	}

	if (msg.type == EventType::PLAYERSHIP_DOWN)
	{
		if (playerLives > 0) // reduce life
		{
			PlayerDead();
		}
		else // end game
		{
			GameOver();
		}
	}

	if (msg.type == EventType::ENEMY_DOWN)
	{
		m_shakeTime += SHAKE_PER_EXPLOSION;
		if(msg.pSource->GetType() != ObjectType::MISSILE) EnemyDead(); // dont count missiles as enemies, but still cause the explosion shake
	}

	if (msg.type == EventType::EXTRA_LIFE) // increase life
	{
		playerLives++;
	}
}

void LevelManager::GameOver() // send gameover message, and stop engine sound
{
	ObjectManager::Message gameOverMsg;
	gameOverMsg.type = EventType::GAME_OVER;
	m_objManager->SendMsg(gameOverMsg);
	isOver = true;
	m_soundSystem->StopEngineSound();
}

void LevelManager::AddScore(int scoreGained)
{
	score = score + scoreGained;
}

void LevelManager::Update(float frametime)
{
	if (m_shakeTime > 0) // screen shake on explosions
	{
		m_shakeTime -= frametime;

		MyDrawEngine::GetInstance()->theCamera.PlaceAt(Vector2D(rand() % 24 - 12.0f, rand() % 24 - 12.0f));
	}
	else
	{
		MyDrawEngine::GetInstance()->theCamera.PlaceAt(Vector2D(0, 0));
	}


	if (numEnemies <= 0 && levelNumber != 3 && !isOver) // next level popup
	{
		MyDrawEngine* pDraw = MyDrawEngine::GetInstance();
		pDraw->WriteText(850, 400, L"Level Complete! ", MyDrawEngine::GREEN);
		pDraw->WriteText(850, 450, L"Next Level Starting in ", MyDrawEngine::GREEN);
		pDraw->WriteInt(850, 500, endLevelTimer, MyDrawEngine::GREEN);


		endLevelTimer -= frametime;
		if (endLevelTimer <=0) // start next level
		{
			ObjectManager::Message nextLevelMsg;
			nextLevelMsg.type = EventType::LEVEL_START;
			m_objManager->SendMsg(nextLevelMsg);

			StartLevel();
			endLevelTimer = 5.0f;
		}
	}
	
}

