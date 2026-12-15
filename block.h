#ifndef BLOCK_H
#define BLOCK_H

#include "raylib.h"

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

void initBlocks();
void freeBlocks();

int getBlockCount();
Block *getBlocks();

void drawBlock(Block block, int size);

void placeBlock(Vector2 position, BlockType type);
void removeBlock(Vector2 position);

#endif
