/*
** EPITECH PROJECT, 2026
** main.c
** File description:
** panoramix
*/

#include "panoramix.h"
#include "battle.h"

static bool display_help(char *argv[])
{
    for (unsigned int i = 0; argv[i] != NULL; i++)
        if (!strcmp("-h", argv[i]) || !strcmp("--help", argv[i])) {
            printf("USAGE: ./panoramix <nb_villagers> <pot_size> ");
            printf("<nb_fights> <nb_refills>\n");
            return true;
        }
    return false;
}

int main(int argc, char *argv[])
{
    config_t *config = NULL;

    if (display_help(argv))
        return PANORAMIX_SUCCESS;
    if (argc != 5) {
        printf("USAGE: ./panoramix <nb_villagers> <pot_size> ");
        printf("<nb_fights> <nb_refills>\n");
        return PANORAMIX_FAILURE;
    }
    config = parse_args(argv);
    if (!config)
        return PANORAMIX_FAILURE;
    start_battle(config);
    free(config);
    return PANORAMIX_SUCCESS;
}
