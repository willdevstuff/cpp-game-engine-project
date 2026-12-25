#pragma once
#include "mydrawengine.h"
#include "Shapes.h"
#include <list>
#include "gametimer.h"
#include <memory>
enum class EventType { OBJECT_DESTROYED, EXPLOSION, BULLET_FIRED, LEVEL_START, ROCK_DESTROYED, PLAYERSHIP_DOWN, ENEMY_DOWN, GAME_OVER, GAME_WON, EXTRA_LIFE }; // types of event to handle
class GameObject;  // <- soft dependancy  (dont need to anything ABOUT the class. just that it exists)
class LevelManager;
class Game;

class ObjectManager
{
	private:
		std::list<std::unique_ptr<GameObject>> pObjectList; // this is a better method. smart pointers; removing from the list auto-deletes the objects, saving hassle.
		LevelManager* m_lvlManager;
		Game* m_gameRef;

	public:
		struct Message  // messages to be used by messaging system
		{
			EventType type;
			Vector2D location;
			GameObject* pSource;
			int otherData;
		};
		void AddObject(std::unique_ptr<GameObject> pNewObject); //newer method. takes ownership of the object.
		void UpdateAll(float frametime);
		void RenderAll();
		void DeleteInactive();
		void DeleteAll();
		void CheckAllCollisions();
		void SendMsg(Message msg);
		void SetLvlManager(LevelManager* lvlManager);
		void SetGameCode(Game* gameRef);
};
