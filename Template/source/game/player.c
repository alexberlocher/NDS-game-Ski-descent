/**
 * @file player.c
 * @brief Player (skier) implementation for Ski Descent
 *
 * Handles player movement, position, and collision box.
 */

#include "player.h"

void player_init(Player* player) {
    player->x = PLAYER_START_X;
    player->y = PLAYER_START_Y;
    player->width = PLAYER_WIDTH;
    player->height = PLAYER_HEIGHT;
    player->speed = PLAYER_SPEED;
    player->active = true;
}

void player_moveLeft(Player* player) {
    if (!player->active) return;

    player->x -= player->speed;

    // Keep within screen bounds (left edge)
    if (player->x < 0) {
        player->x = 0;
    }
}

void player_moveRight(Player* player) {
    if (!player->active) return;

    player->x += player->speed;

    // Keep within screen bounds (right edge)
    if (player->x > SCREEN_WIDTH - player->width) {
        player->x = SCREEN_WIDTH - player->width;
    }
}

void player_getCollisionBox(Player* player, CollisionBox* box) {
    box->x = player->x;
    box->y = player->y;
    box->width = player->width;
    box->height = player->height;
}

void player_reset(Player* player) {
    player->x = PLAYER_START_X;
    player->y = PLAYER_START_Y;
    player->active = true;
}
