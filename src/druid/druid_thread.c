/*
** EPITECH PROJECT, 2026
** druid_thread.c
** File description:
** panoramix
*/

#include "druid.h"

druid_t *get_druid_arg(config_t *config, battle_t *battle)
{
    druid_t *druid = malloc(sizeof(druid_t));

    if (!druid)
        return NULL;
    druid->battle = battle;
    druid->config = config;
    return druid;
}

static void fill_the_pot(druid_t *args)
{
    args->battle->nb_refills_done++;
    for (unsigned int i = 0; i < args->config->POT_SIZE; i++)
        sem_post(&args->battle->sem_potions);
    fprintf(stdout, DRUID_REFILL_MSG,
        args->config->NB_REFILLS - args->battle->nb_refills_done);
    if (args->battle->nb_refills_done == args->config->NB_REFILLS)
        fprintf(stdout, "%s", DRUID_OUT_MSG);
}

void *druid(void *arg)
{
    druid_t *args = (druid_t *)arg;
    int nb_potions_left = 0;

    fprintf(stdout, DRUID_START_MSG);
    while (args->battle->nb_refills_done != args->config->NB_REFILLS) {
        sem_wait(&args->battle->sem_druid);
        pthread_mutex_lock(&args->battle->mutex_pot);
        if (args->battle->nb_villagers_out == args->config->NB_VILLAGERS) {
            pthread_mutex_unlock(&args->battle->mutex_pot);
            break;
        }
        sem_getvalue(&args->battle->sem_potions, &nb_potions_left);
        if (nb_potions_left == 0 &&
        args->battle->nb_refills_done < args->config->NB_REFILLS)
            fill_the_pot(args);
        args->battle->druid_call = false;
        pthread_mutex_unlock(&args->battle->mutex_pot);
    }
    free(args);
    return NULL;
}
