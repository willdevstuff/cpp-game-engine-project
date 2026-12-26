#include "raylib.h"

int main()
{
	const int screenWidth = 1280;
	const int screenHeight = 720;

	InitWindow(screenWidth, screenHeight, "Starshift (raylib)");
	SetTargetFPS(60);

	Image shipImage = LoadImage(ASSET_PATH "ship.bmp");
	ImageFormat(&shipImage, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
	ImageColorReplace(&shipImage, BLACK, BLANK); 	// Add transparency channel where black = transparent
	Texture2D ship = LoadTextureFromImage(shipImage);
	UnloadImage(shipImage); // copy for gpu

	while (!WindowShouldClose()) // true when the window is closed or Escape is pressed
	{
		BeginDrawing();
		ClearBackground(DARKBLUE);
		DrawTexture(ship, (screenWidth - ship.width) / 2, (screenHeight - ship.height) / 2, WHITE);
		DrawText("Hello from raylib!", 20, 20, 20, GREEN);
		DrawFPS(20, 50);
		EndDrawing();
	}

	UnloadTexture(ship);
	CloseWindow();
	return 0;
}