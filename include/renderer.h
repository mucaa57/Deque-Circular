
#ifndef RENDERER_H
#define RENDERER_H

#include <SDL3/SDL.h>
#include "deque.h"
#include "animation.h"

#define WINDOW_WIDTH 1000
#define WINDOW_HEIGHT 650

void renderer_inicializar(SDL_Renderer *renderer);

void renderer_encerrar(void);

void renderer_desenhar_deque(
    SDL_Renderer *renderer,
    const Deque *deque,
    const Animacao *animacao);

void renderer_desenhar_interface(
    SDL_Renderer *renderer,
    int valor,
    const char *mensagem,
    size_t tamanho,
    bool animando);

void renderer_desenhar(
    SDL_Renderer *renderer,
    const Deque *deque,
    const Animacao *animacao,
    int valor,
    const char *mensagem);

#endif
