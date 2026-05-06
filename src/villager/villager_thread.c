/*
** EPITECH PROJECT, 2026
** villager_thread.c
** File description:
** panoramix
*/

#include "villager.h"

villager_t *get_villager_arg
(config_t *config, battle_t *battle, unsigned int id)
{
    villager_t *villager = malloc(sizeof(villager_t));

    if (!villager)
        return NULL;
    villager->battle = battle;
    villager->config = config;
    villager->out_of_combat = false;
    villager->nb_fights_done = 0;
    villager->id = id;
    return villager;
}

static void take_potion(villager_t *args, int nb_potions_left)
{
    int nb_fights_left = 0;

    if (nb_potions_left == 0 && !args->battle->druid_call) {
        fprintf(stdout, VILLAGER_CALL_DRUID_MSG, args->id);
        args->battle->druid_call = true;
        pthread_mutex_unlock(&args->battle->mutex_pot);
        sem_post(&args->battle->sem_druid);
        sem_wait(&args->battle->sem_potions);
    } else {
        pthread_mutex_unlock(&args->battle->mutex_pot);
        sem_wait(&args->battle->sem_potions);
    }
    args->nb_fights_done++;
    nb_fights_left = args->config->NB_FIGHTS - args->nb_fights_done;
    fprintf(stdout, VILLAGER_FIGHT_MSG, args->id, nb_fights_left);
}

static void handle_pot(villager_t *args)
{
    int nb_potions_left = 0;
    int nb_refills_left =
    args->config->NB_REFILLS - args->battle->nb_refills_done;

    pthread_mutex_lock(&args->battle->mutex_pot);
    sem_getvalue(&args->battle->sem_potions, &nb_potions_left);
    if (nb_potions_left == 0 && nb_refills_left == 0) {
        args->battle->nb_villagers_out++;
        pthread_mutex_unlock(&args->battle->mutex_pot);
        args->out_of_combat = true;
        return;
    }
    fprintf(stdout, VILLAGER_DRINK_MSG, args->id, nb_potions_left);
    take_potion(args, nb_potions_left);
}

void *villager(void *arg)
{
    villager_t *args = (villager_t *)arg;

    fprintf(stdout, VILLAGER_START_MSG, args->id);
    while (args->battle->nb_villagers_out != args->config->NB_VILLAGERS) {
        if (args->out_of_combat)
            continue;
        if (args->nb_fights_done == args->config->NB_FIGHTS) {
            args->out_of_combat = true;
            pthread_mutex_lock(&args->battle->mutex_pot);
            args->battle->nb_villagers_out++;
            sem_post(&args->battle->sem_druid);
            pthread_mutex_unlock(&args->battle->mutex_pot);
            continue;
        }
        handle_pot(args);
    }
    fprintf(stdout, VILLAGER_SLEEP_MSG, args->id);
    free(args);
    return NULL;
}
