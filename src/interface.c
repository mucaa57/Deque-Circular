
#include "interface.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define ANIMATION_DURATION 0.6f

static void mensagem(
    Interface *interface,
    const char *texto)
{
    if (!interface || !texto)
        return;

    snprintf(interface->mensagem,
             sizeof(interface->mensagem),
             "%s",
             texto);
}

void interface_inicializar(Interface *interface)
{
    if (!interface)
        return;

    interface->valor = 0;
    interface->campo_ativo = false;
    interface->animando = false;

    mensagem(interface, "Aplicacao iniciada.");
}

void interface_definir_mensagem(
    Interface *interface,
    const char *texto)
{
    mensagem(interface, texto);
}

static void iniciar_operacao(
    Interface *interface,
    Deque *deque,
    Animacao *animacao,
    TipoAnimacao tipo)
{
    if (animation_ativa(animacao))
    {
        mensagem(interface,
                 "Aguarde a animacao terminar.");
        return;
    }

    if ((tipo == ANIM_REMOVER_INICIO ||
         tipo == ANIM_REMOVER_FIM) &&
        deque_vazio(deque))
    {
        mensagem(interface,
                 "Deque vazio: remocao impossivel.");
        return;
    }

    if (animation_iniciar(
            animacao,
            tipo,
            interface->valor,
            ANIMATION_DURATION))
    {
        interface->animando = true;
        mensagem(interface, "Operacao em andamento...");
    }
}

void interface_processar_evento(
    Interface *interface,
    SDL_Event *evento,
    Deque *deque,
    Animacao *animacao)
{
    if (!interface || !evento || !deque || !animacao)
        return;

    switch (evento->type)
    {
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
    {
        if (evento->button.button != SDL_BUTTON_LEFT)
            break;

        float x = evento->button.x;
        float y = evento->button.y;

        if (x >= 50 && x <= 200 &&
            y >= 55 && y <= 100)
        {
            interface->campo_ativo = true;
            SDL_StartTextInput(SDL_GetWindowFromID(
                evento->button.windowID));
            mensagem(interface, "Digite um valor.");
            break;
        }

        interface->campo_ativo = false;

        SDL_StopTextInput(SDL_GetWindowFromID(
            evento->button.windowID));

        if (y >= 55 && y <= 100)
        {
            if (x >= 230 && x <= 380)
                iniciar_operacao(interface, deque, animacao,
                                 ANIM_INSERIR_INICIO);

            else if (x >= 410 && x <= 560)
                iniciar_operacao(interface, deque, animacao,
                                 ANIM_INSERIR_FIM);

            else if (x >= 590 && x <= 740)
                iniciar_operacao(interface, deque, animacao,
                                 ANIM_REMOVER_INICIO);

            else if (x >= 770 && x <= 920)
                iniciar_operacao(interface, deque, animacao,
                                 ANIM_REMOVER_FIM);
        }

        break;
    }

    case SDL_EVENT_TEXT_INPUT:
    {
        if (!interface->campo_ativo)
            break;

        char *fim = NULL;
        long valor = strtol(evento->text.text, &fim, 10);

        if (fim != evento->text.text &&
            *fim == '\0' &&
            valor >= -2147483647L - 1 &&
            valor <= 2147483647L)
        {
            interface->valor = (int)valor;
            mensagem(interface, "Valor atualizado.");
        }

        break;
    }

    case SDL_EVENT_KEY_DOWN:
    {
        if (evento->key.key == SDLK_BACKSPACE &&
            interface->campo_ativo)
        {
            interface->valor = 0;
            mensagem(interface, "Valor apagado.");
        }

        if (evento->key.key == SDLK_ESCAPE)
        {
            interface->campo_ativo = false;
            mensagem(interface, "Campo desativado.");
        }

        break;
    }

    default:
        break;
    }
}

void interface_atualizar(
    Interface *interface,
    Deque *deque,
    Animacao *animacao)
{
    (void)deque;

    if (!interface || !animacao)
        return;

    if (!animation_ativa(animacao))
        interface->animando = false;
}
