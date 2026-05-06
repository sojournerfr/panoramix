/*
** EPITECH PROJECT, 2026
** handle_battle.c
** File description:
** panoramix
*/

#include "battle.h"

static bool init_semaphores(battle_t *battle, config_t *config)
{
    if (!config)
        return false;
    if (sem_init(&battle->sem_druid, 0, 0) != 0) {
        fprintf(stderr, "Error (init_semaphores): sem_druid failed.\n");
        return false;
    }
    if (sem_init(&battle->sem_potions, 0, config->POT_SIZE) != 0) {
        fprintf(stderr, "Error (init_semaphores): sem_potions failed.\n");
        sem_destroy(&battle->sem_druid);
        return false;
    }
    return true;
}

static bool init_mutex(battle_t *battle)
{
    if (pthread_mutex_init(&battle->mutex_pot, NULL) != 0) {
        fprintf(stderr, "Error (init_mutex): mutex_pot failed.\n");
        sem_destroy(&battle->sem_druid);
        sem_destroy(&battle->sem_potions);
        return false;
    }
    return true;
}

battle_t *init_battle(config_t *config)
{
    battle_t *battle = NULL;

    if (!config)
        return NULL;
    battle = malloc(sizeof(battle_t));
    if (!battle) {
        fprintf(stderr, "Error (init_battle): Memory allocation failed.\n");
        return NULL;
    }
    battle->druid_call = false;
    battle->nb_refills_done = 0;
    battle->nb_villagers_out = 0;
    if (!init_semaphores(battle, config) || !init_mutex(battle)) {
        free(battle);
        return NULL;
    }
    return battle;
}

void destroy_battle(battle_t *battle)
{
    if (battle) {
        sem_destroy(&battle->sem_druid);
        sem_destroy(&battle->sem_potions);
        pthread_mutex_destroy(&battle->mutex_pot);
        free(battle);
    }
}
