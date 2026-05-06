/*
** EPITECH PROJECT, 2026
** battle.h
** File description:
** panoramix
*/

#ifndef BATTLE_H
    #define BATTLE_H

    #include <pthread.h>
    #include <semaphore.h>
    #include <stdbool.h>

    #include "panoramix.h"

typedef struct battle_s {
    unsigned int nb_villagers_out;
    unsigned int nb_refills_done;
    bool druid_call;
    sem_t sem_druid;
    sem_t sem_potions;
    pthread_mutex_t mutex_pot;
} battle_t;

battle_t *init_battle(config_t *config);
void destroy_battle(battle_t *battle);

void start_battle(config_t *config);

#endif
