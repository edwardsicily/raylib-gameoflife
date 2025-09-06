#include <raylib.h>
#include "simulation.hpp"

int main()
{
	const int WINDOW_WIDTH = 1000;
	const int WINDOW_HEIGHT = 1000;
	const int CELL_SIZE = 10;

	// Tell the window to use vsync and work on high DPI displays
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

	// Create the window and OpenGL context
	InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Game of Life");
	SetTargetFPS(12);

	Simulation simulation{WINDOW_WIDTH - 100, WINDOW_HEIGHT - 100, CELL_SIZE};

	while (!WindowShouldClose())
	{

		if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
		{
			Vector2 mousePosition = GetMousePosition();
			int row = mousePosition.y / CELL_SIZE;
			int column = mousePosition.x / CELL_SIZE;
			simulation.toggleCell(row, column);
		}
		else if (IsKeyPressed(KEY_SPACE))
		{
			simulation.ToggleSimulationRunningState();
		}
		else if (IsKeyPressed(KEY_C))
		{
			simulation.ClearGrid();
		}
		else if (IsKeyPressed(KEY_R))
		{
			simulation.CreateRandomState();
		}

		simulation.Update();
		// drawing
		BeginDrawing();

		// Setup the back buffer for drawing (clear color and depth buffers)
		ClearBackground(BLACK);

		simulation.Draw();

		// end the frame and get ready for the next one  (display frame, poll input, etc...)
		EndDrawing();
	}

	// destroy the window and cleanup the OpenGL context
	CloseWindow();
	return 0;
}
