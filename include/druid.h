/*
** EPITECH PROJECT, 2026
** druid.h
** File description:
** panoramix
*/

#ifndef DRUID_H
    #define DRUID_H

    #include "battle.h"

extern const char DRUID_START_MSG[];
extern const char DRUID_REFILL_MSG[];
extern const char DRUID_OUT_MSG[];

typedef struct druid_s {
    config_t *config;
    battle_t *battle;
} druid_t;

void *druid(void *arg);
druid_t *get_druid_arg(config_t *config, battle_t *battle);

#endif
