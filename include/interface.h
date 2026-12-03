
#ifndef INTERFACE_H
#define INTERFACE_H

#include <SDL3/SDL.h>
#include <stdbool.h>
#include <stddef.h>

#include "deque.h"
#include "animation.h"

#define INTERFACE_TAMANHO_ENTRADA 32

typedef struct
{
    int valor;

    // Controle do campo de entrada
    char entrada[INTERFACE_TAMANHO_ENTRADA];
    size_t entrada_tamanho;

    bool campo_ativo;
    bool animando;

    char mensagem[128];

} Interface;

// Inicializa a interface
void interface_inicializar(Interface *interface);

// Processa eventos do SDL
void interface_processar_evento(
    Interface *interface,
    SDL_Event *evento,
    Deque *deque,
    Animacao *animacao);

// Atualiza o estado da interface
void interface_atualizar(
    Interface *interface,
    Deque *deque,
    Animacao *animacao);

// Atualiza a mensagem exibida
void interface_definir_mensagem(
    Interface *interface,
    const char *mensagem);

#endif
