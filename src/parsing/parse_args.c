/*
** EPITECH PROJECT, 2026
** parse_args.c
** File description:
** panoramix
*/

#include "panoramix.h"

static unsigned int get_int_from_arg(const char *arg)
{
    long value = 0;
    char *endptr = NULL;

    if (!arg || arg[0] == '\0')
        return 0;
    value = strtol(arg, &endptr, 10);
    if (*endptr != '\0' || value > INT_MAX || value <= 0)
        return 0;
    return (int)value;
}

config_t *parse_args(char *argv[])
{
    config_t *config = malloc(sizeof(config_t));

    if (!config) {
        fprintf(stderr, "Error (parse_args): Memory allocation failed.\n");
        return NULL;
    }
    for (unsigned int i = 1; i < 5; i++)
        if (!get_int_from_arg(argv[i])) {
            fprintf(stderr, "USAGE: ./panoramix <nb_villagers> <pot_size> ");
            fprintf(stderr, "<nb_fights> <nb_refills>\n");
            fprintf(stderr, "Values must be >0.\n");
            free(config);
            return NULL;
        }
    config->NB_VILLAGERS = get_int_from_arg(argv[1]);
    config->POT_SIZE = get_int_from_arg(argv[2]);
    config->NB_FIGHTS = get_int_from_arg(argv[3]);
    config->NB_REFILLS = get_int_from_arg(argv[4]);
    return config;
}
