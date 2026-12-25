#pragma once
// Helpers for placing text so it fits on any screen size

constexpr int DESIGN_HEIGHT = 1080; // the text was first laid out on a 1920 x 1080 screen

// Converts a height from the 1080 layout to the matching height on this screen
inline int ScaleY(int y, int screenHeight)
{
	return y * screenHeight / DESIGN_HEIGHT;
}
