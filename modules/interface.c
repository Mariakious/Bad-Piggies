//interface.c
#include "raylib.h"
#include "interface.h"
#include "state.h"
#include "math.h"
#include <stdio.h>

//Needed assets
Texture2D img_snake;
Texture2D img_apple;
Texture2D img_eagle;
Texture2D img_tile;
//this sound is not currently used
Sound snd_gameover;

Music game_snd;

//camera size 800x800 to not have objects disappearing
#define CAMERA_WIDTH 800
#define CAMERA_HEIGHT 800

//loading assets and music
void interface_init() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Angry Birds VS Pigs: The Battle of the Egg");
    
    InitAudioDevice();    

    img_snake = LoadTexture("assets/img_snake.png");
    img_apple = LoadTexture("assets/img_apple.png");
    img_eagle = LoadTexture("assets/img_eagle.png");
    img_tile = LoadTexture("assets/img_tile.png");
    
    snd_gameover = LoadSound("assets/snd_gameover.ogg");
    game_snd = LoadMusicStream("assets/game_snd.ogg"); 

    PlayMusicStream(game_snd);
    SetMusicVolume(game_snd, 0.5f);	
    SetTargetFPS(60);
}

//closing the window of the game after
//ESC
void interface_close() {
    UnloadTexture(img_snake);
    UnloadTexture(img_apple);
    UnloadTexture(img_eagle);
    UnloadTexture(img_tile);
    
    UnloadMusicStream(game_snd);
    UnloadSound(snd_gameover);

    CloseAudioDevice();
    CloseWindow();
}

//drawing all the visuals
void interface_draw_frame(State state) {
    UpdateMusicStream(game_snd);
    StateInfo info = state_info(state);
    Vector2 head = *(Vector2*)list_node_value(info->snake, list_last(info->snake));

    // - - Camera - -
    Vector2 cam_top_left = {
        head.x - CAMERA_WIDTH / 2,
        head.y - CAMERA_HEIGHT / 2
    };
    Vector2 cam_bottom_right = {
        head.x + CAMERA_WIDTH / 2,
        head.y + CAMERA_HEIGHT / 2
    };

    List visible_objects = state_objects(state, cam_top_left, cam_bottom_right);

    BeginDrawing();
    ClearBackground(LIME);

    // - - Draw Scrolling Background - -
    
	const float TILE_SCALE = 0.3f;
 	int scaled_width = (int)(img_tile.width * TILE_SCALE);
    	int scaled_height = (int)(img_tile.height * TILE_SCALE);

	int first_tile_x = ((int)cam_top_left.x / scaled_width) * scaled_width - scaled_width;
    int first_tile_y = ((int)cam_top_left.y / scaled_height) * scaled_height - scaled_height;

    for (int x = first_tile_x; x < cam_bottom_right.x; x += scaled_width) {
        for (int y = first_tile_y; y < cam_bottom_right.y; y += scaled_height) {
            Rectangle source = { 0, 0, img_tile.width, img_tile.height };
            Rectangle dest = { x - cam_top_left.x, y - cam_top_left.y, scaled_width, scaled_height };
            Vector2 origin = { 0, 0 };

            DrawTexturePro(img_tile, source, dest, origin, 0, WHITE);
        }
    }	


   
    // - - Calculate head direction for rotation - -
    ListNode last = list_last(info->snake);
    float head_angle = 0;

    if (last != LIST_EOF) {
        ListNode prev = list_first(info->snake);
        while (list_next(info->snake, prev) != last) {
            prev = list_next(info->snake, prev);
        }
        
        if (prev != LIST_EOF) {
            Vector2 prev_pos = *(Vector2*)list_node_value(info->snake, prev);
            Vector2 dir = { head.x - prev_pos.x, head.y - prev_pos.y };
            head_angle = atan2f(dir.y, dir.x) * (180.0f / PI);
        }
    }

    //- - Draw Snake - -
    for (ListNode node = list_first(info->snake); node != LIST_EOF; node = list_next(info->snake, node)) {
        Vector2* pos = list_node_value(info->snake, node);
        Vector2 screen_pos = {
            pos->x - cam_top_left.x,
            pos->y - cam_top_left.y
        };

        Rectangle source = { 0, 0, img_snake.width, img_snake.height };
        Rectangle dest = { screen_pos.x - (1.7f * SNAKE_SIZE) / 2, screen_pos.y - (1.7f * SNAKE_SIZE) / 2, 1.7f * SNAKE_SIZE, 1.7f * SNAKE_SIZE };
        Vector2 origin = { dest.width / 2, dest.height / 2 };
	
	//- - drawing shadow - -
 	DrawEllipse(screen_pos.x - 22, screen_pos.y - 5, dest.width * 0.4f, dest.height * 0.25f, Fade(BLACK, 0.3f));
	
        if (node == list_last(info->snake)) {
            DrawTexturePro(img_snake, source, dest, origin, head_angle, WHITE);
        }
        else {
            DrawTexturePro(img_snake, source, dest, origin, 0, WHITE);
        }
    }

    //-- Draw Visible Objects --
    for (ListNode node = list_first(visible_objects); node != LIST_EOF; node = list_next(visible_objects, node)) {
        Object obj = list_node_value(visible_objects, node);
        Vector2 screen_pos = {
            obj->position.x - cam_top_left.x,
            obj->position.y - cam_top_left.y
        };

        Rectangle source = { 0, 0, img_apple.width, img_apple.height };
        Rectangle dest;
        Vector2 origin;

        if (obj->type == APPLE) {
            dest = (Rectangle){ screen_pos.x - (1.5f * SNAKE_SIZE) / 2, screen_pos.y - (1.5f * SNAKE_SIZE) / 2, 1.5f * SNAKE_SIZE, 1.5f * SNAKE_SIZE };
            origin = (Vector2){ dest.width / 2, dest.height / 2 };
            // - - Draw Shadow - -
	    DrawEllipse(screen_pos.x - 22, screen_pos.y -5, dest.width * 0.4f, dest.height * 0.25f, Fade(BLACK, 0.3f));

	    DrawTexturePro(img_apple, source, dest, origin, 0, WHITE);
        }
        else if (obj->type == EAGLE) {
            dest = (Rectangle){ screen_pos.x - (2.0f * SNAKE_SIZE) / 2, screen_pos.y - (2.0f * SNAKE_SIZE) / 2, 2.0f * SNAKE_SIZE, 2.0f * SNAKE_SIZE };
            origin = (Vector2){ dest.width / 2, dest.height / 2 };
        // - - Draw Shadow - -
	DrawEllipse(screen_pos.x - 22, screen_pos.y + 5, dest.width * 0.4f, dest.height * 0.25f, Fade(BLACK, 0.3f));
    
	DrawTexturePro(img_eagle, source, dest, origin, 0, WHITE);
        }
    }

    list_destroy(visible_objects);

    //-- Score and FPS --
    DrawText(TextFormat("Score: %d", info->score), 10, 10, 20, BLACK);
    DrawFPS(SCREEN_WIDTH - 80, 10);

    //-- Game Over --
    if (!info->playing) {
        
        DrawText("GAME OVER", SCREEN_WIDTH / 2 - 100, SCREEN_HEIGHT / 2 - 50, 40, RED);
        DrawText("Press ENTER to Restart", SCREEN_WIDTH / 2 - 120, SCREEN_HEIGHT / 2 + 10, 20, DARKGRAY);
    }

    EndDrawing();
}
