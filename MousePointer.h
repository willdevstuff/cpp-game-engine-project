#pragma once
#include "gameobject.h"
#include "ControlSettings.h"

class MousePointer : public GameObject
{
private:
	Circle2D shape;
	Circle2D collisionShape;
	int red;
	const ControlSettings* pControls;
public:
	void Initialise(const ControlSettings* pControlSettings);
	void SetPosition(Vector2D newPosition);
	void Update(float frametime);
	MousePointer();
	void HandleCollision(GameObject& other);
	IShape2D& GetShape();
};

// mousepointer with custom icon - it spins around and turns red when hovering over enemy objects or rocks