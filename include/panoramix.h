/*
** EPITECH PROJECT, 2026
** panoramix.h
** File description:
** panoramix
*/

#ifndef PANORAMIX_H
    #define PANORAMIX_H

    #define PANORAMIX_SUCCESS 0
    #define PANORAMIX_FAILURE 84

    #include <stdbool.h>
    #include <stdlib.h>
    #include <string.h>
    #include <stdio.h>
    #include <limits.h>

typedef struct config_s {
    unsigned int NB_VILLAGERS;
    unsigned int NB_FIGHTS;
    unsigned int NB_REFILLS;
    unsigned int POT_SIZE;
} config_t;

config_t *parse_args(char *argv[]);

#endif
