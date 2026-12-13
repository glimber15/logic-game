#include "raylib.h"
#include "stdio.h"
#include <math.h>
#include <stdbool.h>
#include <stdlib.h>

typedef enum {
    CONDUCTOR = 1,
    GATE = 2,
    SUPPLY = 3,
    IN = 4,
    OUT = 5
} BlockType;

typedef struct{
    Vector2 position;
    Vector2 size;
    BlockType type;
    Color color;
} Block;

void drawBlock(Block block, int cell_size) {
    DrawRectangle(
            block.position.x * cell_size,
            block.position.y * cell_size,
            block.size.x * cell_size,
            block.size.y * cell_size,
            block.color
    );
}

void drawGrid(int cell_size, Vector2 grid_cell, Vector2 mouse_world, Camera2D camera, Color color) {
    Vector2 world_top_left = GetScreenToWorld2D(
        (Vector2){0, 0}, camera
    );
    Vector2 world_bottom_right = GetScreenToWorld2D(
        (Vector2){GetScreenWidth(), GetScreenHeight()}, camera
    );

    int grid_start_x = floorf(world_top_left.x / cell_size) * cell_size;
    int grid_end_x = floorf(world_bottom_right.x / cell_size) * cell_size;
    int grid_start_y = floorf(world_top_left.y / cell_size) * cell_size;
    int grid_end_y = floorf(world_bottom_right.y / cell_size) * cell_size;
    
    for (int x = grid_start_x; x <= grid_end_x; x += cell_size)
        DrawLine(x, world_top_left.y, x, world_bottom_right.y, color);
    for (int y = grid_start_y; y <= grid_end_y; y += cell_size)
        DrawLine(world_top_left.x, y, world_bottom_right.x, y, color);
}

void drawDebug(Vector2 grid_cell, int block_type) {
    DrawText("Debug (F3)", 0, 0, 8, BLACK);
    DrawText(TextFormat("FPS: %d", GetFPS()), 0, 16, 8, BLACK);
    DrawText(\
        "| CONTROLS |\n"\
        "WASD, ARROW Keys: Move\n"\
        "Mouse Middle: Pan\n"\
        "Mouse Wheel: Zoom\n"\
        "Mouse Left: Place\n"\
        "Mouse Right: Remove\n"\
        "1-5: Select block type\n"\
        "1: CONDUCTOR\n2: GATE\n3: SUPPLY\n4: IN\n5: OUT\n"\
        "0: Deselect block type\n\n"\
        "ESC: Exit Game",
        0, 32, 8, BLACK
    );

    // cell index, follow mouse
    DrawText(
        TextFormat("(%d, %d)", (int)grid_cell.x, (int)grid_cell.y),
        GetMousePosition().x,
        GetMousePosition().y,
        8,
        BLACK
    );
    switch (block_type) {
        case CONDUCTOR:
            DrawText("Conductor", GetMousePosition().x, GetMousePosition().y+8, 8, BLACK);
            break;
        case GATE:
            DrawText("Gate", GetMousePosition().x, GetMousePosition().y+8, 8, BLACK);
            break;
        case SUPPLY:
            DrawText("Supply", GetMousePosition().x, GetMousePosition().y+8, 8, BLACK);
            break;
        case IN:
            DrawText("IN", GetMousePosition().x, GetMousePosition().y+8, 8, BLACK);
            break;
        case OUT:
            DrawText("OUT", GetMousePosition().x, GetMousePosition().y+8, 8, BLACK);
            break;
    }
}

int main(void) {
	const int window_width = 640;
	const int window_height = 360;
   
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);

    InitWindow(window_width, window_height, "Logic Game");

    Font MAIN_FONT = LoadFont("DigitalDisco.ttf");

    HideCursor();
    //SetTargetFPS(60);

    Camera2D camera = {0};
    camera.zoom = 1.0f;

    float mouse_wheel = 0.0f;

    int grid_cell_size = 32;
    Vector2 grid_cell = {0};

    int debug_state = 1; // 0-Hide debug, 1-Show debug
    
    int max_blocks = 8;
    Block *blocks = malloc(max_blocks * sizeof(Block));
    int block_count = 0;
    BlockType current_type = 0;

    while (!WindowShouldClose()) {
        
        Vector2 mouse_world = GetScreenToWorld2D(GetMousePosition(), camera);
        
        Vector2 grid_cell = (Vector2){
            floorf(mouse_world.x / grid_cell_size),
            floorf(mouse_world.y / grid_cell_size)
        };
        
        if (IsKeyPressed(KEY_F3) && !debug_state) debug_state = 1;
        else if (IsKeyPressed(KEY_F3) && debug_state) debug_state = 0;

        // Keyboard movment
        if (IsKeyDown(KEY_W) || (IsKeyDown(KEY_UP)))
            camera.target.y -= (1.0 / camera.zoom) * 2;
        if (IsKeyDown(KEY_A) || (IsKeyDown(KEY_LEFT)))
            camera.target.x -= (1.0 / camera.zoom) * 2;
        if (IsKeyDown(KEY_S) || (IsKeyDown(KEY_DOWN))) 
            camera.target.y += (1.0 / camera.zoom) * 2;
        if (IsKeyDown(KEY_D) || (IsKeyDown(KEY_RIGHT))) 
            camera.target.x += (1.0 / camera.zoom) * 2;

        // Mouse Panning
        if (IsMouseButtonDown(MOUSE_BUTTON_MIDDLE)) {
            Vector2 delta = GetMouseDelta();
            delta.x /= camera.zoom;
            delta.y /= camera.zoom;

            camera.target.x -= delta.x;
            camera.target.y -= delta.y;
        }

        // Mouse Zooming
        mouse_wheel = GetMouseWheelMove();
        if (mouse_wheel != 0) {
            Vector2 mouse = GetMousePosition();

            camera.offset = mouse;
            camera.target = mouse_world;
            camera.zoom += mouse_wheel * 0.1f;

            if (camera.zoom < 0.2f) camera.zoom = 0.2f;
            else if (camera.zoom > 4.0f) camera.zoom = 4.0f;
        }
        if (IsKeyPressed(KEY_ZERO)) current_type = 0;
        if (IsKeyPressed(KEY_ONE)) current_type = 1;
        if (IsKeyPressed(KEY_TWO)) current_type = 2;
        if (IsKeyPressed(KEY_THREE)) current_type = 3;
        if (IsKeyPressed(KEY_FOUR))  current_type = 4;
        if (IsKeyPressed(KEY_FIVE)) current_type = 5;


        // Placing blocks
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && current_type != 0) {
            bool placed = false;

            Block block = {
                .position = grid_cell,
                .size = {1, 1},
                .color = 
                {
                    GetRandomValue(0, 255),
                    GetRandomValue(0, 255),
                    GetRandomValue(0, 255),
                    200
                }
            };

            switch (current_type) {
                case CONDUCTOR:
                    block.color = BROWN;
                    break;
                case GATE:
                    block.color = LIME;
                    break;
                case SUPPLY:
                    block.color = GOLD;
                    break;
                case IN:
                    block.color = BLUE;
                    break;
                case OUT:
                    block.color = RED;
                    break;
            }

            // replace block
            for (int i = 0; i < block_count; i++) {
                if (blocks[i].position.x == grid_cell.x && blocks[i].position.y == grid_cell.y) {
                    blocks[i] = block;
                    placed = true;
                    break;
                }
            }

            // Place new block
            if (!placed) {
                if (block_count+1 > max_blocks) {
                    Block *new_blocks = realloc(blocks, (max_blocks + 8) * sizeof(Block));
                    if (new_blocks != NULL) {
                        blocks = new_blocks;
                        max_blocks += 8;
                    }
                }
                blocks[block_count] = block;
                block_count++;
            }
        }

        // Remove a block
        if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
            for (int i = 0; i < block_count; i++) {
                if (blocks[i].position.x == grid_cell.x && blocks[i].position.y == grid_cell.y) {
                    blocks[i] = blocks[block_count - 1];
                    block_count--;
                    break;
                }
            }
        }

        BeginDrawing();

        ClearBackground(RAYWHITE);

        BeginMode2D(camera);

        drawGrid(grid_cell_size, grid_cell, mouse_world, camera, LIGHTGRAY);

        DrawTextEx(MAIN_FONT, "HELLO,", (Vector2){128, 128}, 64, 2, PINK);
        DrawTextEx(MAIN_FONT, "Welcome to Logic-Game", (Vector2){128, 192}, 32, 2, BLUE);

        for (int i = 0; i < block_count; i++) {
            drawBlock(blocks[i], grid_cell_size);
        }

        // hovered grid cell
        DrawRectangleLines(
            grid_cell.x * grid_cell_size,
            grid_cell.y * grid_cell_size,
            grid_cell_size,
            grid_cell_size,
            ORANGE
        );

        EndMode2D();

        if (debug_state) {
            drawDebug(grid_cell, current_type);
        }

        // Custom Mouse Cursor
        DrawCircle(GetMousePosition().x, GetMousePosition().y, 2, MAROON);
        
        EndDrawing();
    }

    free(blocks);

    CloseWindow();
}
