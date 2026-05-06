/*
** EPITECH PROJECT, 2026
** villager.h
** File description:
** panoramix
*/

#ifndef VILLAGER_H
    #define VILLAGER_H

    #include <unistd.h>

    #include "battle.h"

extern const char VILLAGER_START_MSG[];
extern const char VILLAGER_DRINK_MSG[];
extern const char VILLAGER_CALL_DRUID_MSG[];
extern const char VILLAGER_FIGHT_MSG[];
extern const char VILLAGER_SLEEP_MSG[];

typedef struct villager_s {
    config_t *config;
    battle_t *battle;
    unsigned int id;
    bool out_of_combat;
    unsigned int nb_fights_done;
} villager_t;

void *villager(void *arg);
villager_t *get_villager_arg
(config_t *config, battle_t *battle, unsigned int id);

#endif
