/*
** EPITECH PROJECT, 2026
** start_battle.c
** File description:
** panoramix
*/

#include "battle.h"
#include "villager.h"
#include "druid.h"

static bool add_panoramix
(pthread_t *panoramix, config_t *config, battle_t *battle)
{
    druid_t *panoramix_arg = get_druid_arg(config, battle);

    if (!panoramix_arg)
        return false;
    if (pthread_create(panoramix, NULL, druid, panoramix_arg) != 0) {
        free(panoramix_arg);
        return false;
    }
    return true;
}

static bool add_villagers
(pthread_t **villagers, config_t *config, battle_t *battle)
{
    villager_t *villager_arg = NULL;

    *villagers = malloc(config->NB_VILLAGERS * sizeof(pthread_t));
    if (!*villagers)
        return false;
    for (unsigned int i = 0; i < config->NB_VILLAGERS; i++) {
        villager_arg = get_villager_arg(config, battle, i);
        if (!villager_arg)
            continue;
        pthread_create(&(*villagers)[i], NULL, villager, villager_arg);
    }
    return true;
}

static bool add_gauls(config_t *config, battle_t *battle,
    pthread_t *panoramix, pthread_t **villagers)
{
    if (!add_panoramix(panoramix, config, battle))
        return false;
    if (!add_villagers(villagers, config, battle)) {
        pthread_cancel(*panoramix);
        pthread_join(*panoramix, NULL);
        return false;
    }
    return true;
}

void start_battle(config_t *config)
{
    battle_t *battle = init_battle(config);
    pthread_t *villagers = NULL;
    pthread_t panoramix;

    if (!battle)
        return;
    if (!add_gauls(config, battle, &panoramix, &villagers)) {
        destroy_battle(battle);
        return;
    }
    pthread_join(panoramix, NULL);
    for (unsigned int i = 0; i < config->NB_VILLAGERS; i++)
        pthread_join(villagers[i], NULL);
    free(villagers);
    destroy_battle(battle);
}
