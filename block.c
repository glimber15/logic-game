#include "raylib.h"
#include "stdlib.h"
#include "block.h"

int max_count;
int block_count = 0;
Block *blocks;

void initBlocks() {
    max_count = 8;
    blocks = malloc(max_count * sizeof(Block));
}

void freeBlocks() {
    free(blocks);
}

int getBlockCount() {
    return block_count;
}

Block *getBlocks() {
    return blocks;
}

void drawBlock(Block block, int size) {
    DrawRectangle(
            block.position.x * size,
            block.position.y * size,
            block.size.x * size,
            block.size.y * size,
            block.color
    );
}

void placeBlock(Vector2 position, BlockType type) {
    if (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && type != 0) {
        bool placed = false;

        Block block = {
            .position = position,
            .size = {1, 1}
        };

        switch (type) {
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
        // Replace block
        for (int i = 0; i < block_count; i++) {
            if (blocks[i].position.x == position.x && blocks[i].position.y == position.y && blocks[i].type != type) {
                blocks[i] = block;
                placed = true;
                break;
            }
        }

        if (!placed) {
            // more memory for blocks (+8)
            if (block_count >= max_count) {
                Block *new_blocks = realloc(blocks, (max_count + 8) * sizeof(Block));
                if (new_blocks != NULL) {
                    blocks = new_blocks;
                    max_count += 8;
                }
            }
            blocks[block_count] = block;
            block_count++;
        }
    }
}

void removeBlock(Vector2 position) {
    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
        for (int i = 0; i < block_count; i++) {
            if (blocks[i].position.x == position.x && blocks[i].position.y == position.y) {
                blocks[i] = blocks[block_count - 1];
                block_count--;
                break;
            }
        }
    }
}

