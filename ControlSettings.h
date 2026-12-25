#pragma once
// Player control options. Owned by Game so they last between games, and read by the ship and crosshair

enum class AimMode { MOUSE, KEYBOARD };

struct ControlSettings
{
	AimMode aimMode = AimMode::MOUSE;
};
