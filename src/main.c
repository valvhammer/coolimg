#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>
#include <ctype.h>
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
#define NOB_IMPLEMENTATION
#include "nob.h"

typedef struct {
	Texture2D *items;
	size_t count, capacity;
} Images;

void strtolower(char *str)
{
	for (int i; str[i] != '\0'; i++) {
		tolower(str[i]);
	}
}

int main(int argc, char **argv)
{
	InitWindow(800, 600, "coolimg");

	Images imgs = {0};

	if (argc == 1) { return 1; } else {
		for (size_t i = 1; i < argc; i++) {
			if (strstr(argv[i], ".")) {
				char fn[512];
				strcpy(fn, argv[i]);
				strtok(fn, ".");
				const char *extension = strtok(NULL, ".");
				//strtolower(extension);
				if (strcmp(extension, "png") == 0 || strcmp(extension, "jpg") == 0 || strcmp(extension, "jpeg") == 0 || strcmp(extension, "bmp") == 0 || strcmp(extension, "ppm") == 0 || strcmp(extension, "pbm") == 0 ||
					strcmp(extension, "PNG") == 0 || strcmp(extension, "JPG") == 0 || strcmp(extension, "JPEG") == 0 || strcmp(extension, "BMP") == 0 || strcmp(extension, "PPM") == 0 || strcmp(extension, "PBM") == 0) {
					Texture2D cur = LoadTexture(argv[i]);
					nob_da_append(&imgs, cur);
				}
			}
		}
		// TODO: other options
	}

	SetWindowState(FLAG_WINDOW_RESIZABLE);

	int current_idx = 0;

	while (!WindowShouldClose()) {
		BeginDrawing();

		ClearBackground(BLACK);

		if 		(IsKeyPressed(KEY_LEFT))  current_idx--;
		else if (IsKeyPressed(KEY_RIGHT)) current_idx++;

		int scr_w = GetScreenWidth();
		int scr_h = GetScreenHeight();
		
		int btntotalw = (144 * 2) + 15;
		Vector2 btn1pos = { (scr_w - btntotalw) / 2, scr_h - 75};
		Vector2 btn2pos = { (btn1pos.x + 144 + 15), scr_h - 75 };

		if 		(GuiButton((Rectangle) {btn1pos.x, btn1pos.y, 144, 48}, "<--")) current_idx--;
		else if (GuiButton((Rectangle) {btn2pos.x, btn2pos.y, 144, 48}, "-->")) current_idx++;

		if (current_idx > imgs.count) current_idx = imgs.count;
		if (current_idx < 0) current_idx = 0;

		DrawTextureEx(imgs.items[current_idx], (Vector2) {0, 0}, 0.0f, 1.0f, WHITE);

		EndDrawing();
	} 

	CloseWindow();

	nob_da_free(imgs);
	return 0;
}
