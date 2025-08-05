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
	Nob_File_Paths paths;
	size_t count, capacity;
} Images;

void strtolower(char *str)
{
	for (int i = 0; str[i] != '\0'; i++) {
		str[i] = tolower(str[i]);
	}
}

/* TODOLIST:
 *  - [ ] better scaling
 *  - [ ] more options
 *  - [ ] reading files from folders
 *  - [ ] remove garbage after last idx
 *  - [ ] better buttons, labels
 * */

int main(int argc, char **argv)
{
	SetTraceLogLevel(LOG_NONE);
	InitWindow(800, 600, "coolimg");
	
	Font font = LoadFontEx("fonts/Iosevka-Regular.ttf", 48, 0, 0);

	Images imgs = {0};

	if (argc == 1) { return 1; } else {
		for (size_t i = 1; i < argc; i++) {
			if (strstr(argv[i], ".")) {
				char fn[512];
				strcpy(fn, argv[i]);
				strtok(fn, ".");
				const char *extension = strtok(NULL, ".");
				strtolower(extension);
				if (strcmp(extension, "png") == 0 || strcmp(extension, "jpg") == 0 || strcmp(extension, "jpeg") == 0 || strcmp(extension, "bmp") == 0 || strcmp(extension, "ppm") == 0 || strcmp(extension, "pbm") == 0) {
					Texture2D cur = LoadTexture(argv[i]);
					nob_da_append(&imgs, cur);
					nob_da_append(&imgs.paths, argv[i]);
				}
			}
			else if (strcmp(argv[i], "-version") == 0) {
				fprintf(stderr, "coolimg v4.0.0\n");
				return 1;
			}
			else if (strcmp(argv[i], "-help") == 0) {
				fprintf(stderr, "coolimg v4.0.0\n");
				fprintf(stderr, "usage: coolimg [options] [files]\n");
				fprintf(stderr, "options:\n");
				fprintf(stderr, "    -help       this\n");
				fprintf(stderr, "    -version    print version info\n");
				return 1;
			}
		}
	}

	SetWindowState(FLAG_WINDOW_RESIZABLE);
	SetWindowMinSize(800, 600);

	GuiSetFont(font);
	GuiSetStyle(BUTTON, TEXT_SIZE, 48);

	int current_idx = 0;

	while (!WindowShouldClose()) {
		BeginDrawing();

		ClearBackground(BLACK);

		if 		(IsKeyPressed(KEY_LEFT))  current_idx--;
		else if (IsKeyPressed(KEY_RIGHT)) current_idx++;
		
		int scr_w = GetScreenWidth();
		int scr_h = GetScreenHeight();
		int mon_w = GetMonitorWidth(GetCurrentMonitor());
		int mon_h = GetMonitorHeight(GetCurrentMonitor());
		
		int btntotalw = (144 * 2) + 15;
		Vector2 btn1pos = { (scr_w - btntotalw) / 2, scr_h - 75};
		Vector2 btn2pos = { (btn1pos.x + 144 + 15), scr_h - 75 };

		if 		(GuiButton((Rectangle) {btn1pos.x, btn1pos.y, 144, 48}, "<--")) current_idx--;
		else if (GuiButton((Rectangle) {btn2pos.x, btn2pos.y, 144, 48}, "-->")) current_idx++;

		if (current_idx > imgs.count-1) current_idx = imgs.count-1;
		if (current_idx < 0) current_idx = 0;


back:
		int img_w = imgs.items[current_idx].width;
		int img_h = imgs.items[current_idx].height;

		if (img_w > mon_w || img_h > mon_h) {
			imgs.items[current_idx].width /= 2;
			imgs.items[current_idx].height /= 2;
			goto back;
		}

		if (scr_w < 800 || scr_h < 600) SetWindowSize(800, 600);
		if (scr_w > mon_w || scr_h > mon_h) SetWindowSize(mon_w, mon_h);

		if (img_w != 0 && img_h != 0) if (img_w > scr_w || img_h > scr_h) SetWindowSize(img_w, img_h+150);

		int labelw = MeasureText(imgs.paths.items[current_idx], 28);
		int labelx = (scr_w - labelw) / 2;
		//GuiLabel((Rectangle){ labelx, scr_h - 100, MeasureText(imgs.paths.items[current_idx], 28), 28 }, imgs.paths.items[current_idx]);
		DrawTextEx(font, imgs.paths.items[current_idx] ? imgs.paths.items[current_idx] : "End" , (Vector2) {labelx, scr_h - 100}, 24.0f, 1.0f, WHITE);

		DrawTextureEx(imgs.items[current_idx], (Vector2) {0, 0}, 0.0f, 1.0f, WHITE);

		EndDrawing();
	} 

	CloseWindow();
	
	nob_da_free(imgs.paths);
	nob_da_free(imgs);
	return 0;
}
