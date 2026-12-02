
#ifndef INTERFACE_H
#define INTERFACE_H

#include <SDL3/SDL.h>
#include <stdbool.h>

#include "deque.h"
#include "animation.h"

typedef struct
{
    int valor;
    bool campo_ativo;
    bool animando;

    char mensagem[128];

} Interface;

void interface_inicializar(Interface *interface);

void interface_processar_evento(
    Interface *interface,
    SDL_Event *evento,
    Deque *deque,
    Animacao *animacao);

void interface_atualizar(
    Interface *interface,
    Deque *deque,
    Animacao *animacao);

void interface_definir_mensagem(
    Interface *interface,
    const char *mensagem);

#endif
