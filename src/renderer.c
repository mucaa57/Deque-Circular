
#include "renderer.h"

#include <stdio.h>
#include <math.h>

#define NODE_WIDTH 76.0f
#define NODE_HEIGHT 54.0f
#define NODE_GAP 30.0f

static void cor(
    SDL_Renderer *renderer,
    Uint8 r, Uint8 g, Uint8 b, Uint8 a)
{
    SDL_SetRenderDrawColor(renderer, r, g, b, a);
}

static void retangulo(
    SDL_Renderer *renderer,
    float x, float y,
    float w, float h,
    Uint8 r, Uint8 g, Uint8 b)
{
    SDL_FRect rect = {x, y, w, h};

    cor(renderer, r, g, b, 255);
    SDL_RenderFillRect(renderer, &rect);
}

static void linha(
    SDL_Renderer *renderer,
    float x1, float y1,
    float x2, float y2,
    Uint8 r, Uint8 g, Uint8 b)
{
    cor(renderer, r, g, b, 255);
    SDL_RenderLine(renderer, x1, y1, x2, y2);
}

static void desenhar_seta(
    SDL_Renderer *renderer,
    float x, float y,
    int direcao,
    Uint8 r, Uint8 g, Uint8 b)
{
    linha(renderer, x, y, x - 7 * direcao, y - 5, r, g, b);
    linha(renderer, x, y, x - 7 * direcao, y + 5, r, g, b);
}

static void desenhar_texto(
    SDL_Renderer *renderer,
    const char *texto,
    float x,
    float y)
{
    // Placeholder para futura integração com SDL_ttf.
    // Nesta versão, os valores serão representados
    // visualmente por pequenos indicadores.
    (void)renderer;
    (void)texto;
    (void)x;
    (void)y;
}

static void desenhar_no(
    SDL_Renderer *renderer,
    float x,
    float y,
    int valor,
    bool inicio,
    bool fim)
{
    retangulo(renderer, x, y,
              NODE_WIDTH, NODE_HEIGHT,
              45, 55, 75);

    SDL_FRect interior = {
        x + 3, y + 3,
        NODE_WIDTH - 6,
        NODE_HEIGHT - 6};

    cor(renderer,
        inicio ? 40 : 75,
        fim ? 180 : 130,
        210,
        255);

    SDL_RenderRect(renderer, &interior);

    // Indicador visual do valor.
    int magnitude = valor < 0 ? -valor : valor;

    for (int i = 0; i < 4; i++)
    {
        float largura = (float)((magnitude / (int)pow(10, i)) % 10);

        if (largura > 0)
        {
            retangulo(renderer,
                      x + 12 + i * 13,
                      y + 21,
                      7, 12,
                      230, 235, 245);
        }
    }

    desenhar_texto(renderer, "NO", x, y);
}

void renderer_inicializar(SDL_Renderer *renderer)
{
    if (!renderer)
        return;

    cor(renderer, 25, 28, 36, 255);
}

void renderer_desenhar_deque(
    SDL_Renderer *renderer,
    const Deque *deque,
    const Animacao *animacao)
{
    (void)animacao;

    if (!renderer || !deque)
        return;

    if (deque->tamanho == 0)
        return;

    float total =
        deque->tamanho * NODE_WIDTH +
        (deque->tamanho - 1) * NODE_GAP;

    float inicio_x = (WINDOW_WIDTH - total) / 2.0f;
    float y = 260.0f;

    No *atual = deque->inicio;

    for (size_t i = 0; i < deque->tamanho; i++)
    {
        float x = inicio_x + i * (NODE_WIDTH + NODE_GAP);

        desenhar_no(
            renderer,
            x,
            y,
            atual->valor,
            atual == deque->inicio,
            atual == deque->fim);

        atual = atual->prox;
    }

    // Ligações entre os nós.
    if (deque->tamanho > 1)
    {
        for (size_t i = 0; i < deque->tamanho - 1; i++)
        {
            float x1 = inicio_x + i * (NODE_WIDTH + NODE_GAP);
            float x2 = x1 + NODE_WIDTH + NODE_GAP;

            float meio = (x1 + NODE_WIDTH + x2) / 2.0f;

            linha(renderer,
                  x1 + NODE_WIDTH, y + 17,
                  x2, y + 17,
                  80, 190, 230);

            desenhar_seta(renderer, x2 - 3, y + 17, 1,
                          80, 190, 230);

            linha(renderer,
                  x2, y + 39,
                  x1 + NODE_WIDTH, y + 39,
                  230, 170, 80);

            desenhar_seta(renderer, x1 + NODE_WIDTH + 3,
                          y + 39, -1,
                          230, 170, 80);

            (void)meio;
        }

        // Representação circular simplificada.
        float primeiro = inicio_x + NODE_WIDTH / 2;
        float ultimo = inicio_x + total - NODE_WIDTH / 2;

        linha(renderer, primeiro, y,
              primeiro, y - 75,
              80, 190, 230);

        linha(renderer, primeiro, y - 75,
              ultimo, y - 75,
              80, 190, 230);

        linha(renderer, ultimo, y - 75,
              ultimo, y,
              80, 190, 230);

        linha(renderer, ultimo, y + NODE_HEIGHT,
              ultimo, y + 85,
              230, 170, 80);

        linha(renderer, ultimo, y + 85,
              primeiro, y + 85,
              230, 170, 80);

        linha(renderer, primeiro, y + 85,
              primeiro, y + NODE_HEIGHT,
              230, 170, 80);
    }
}

void renderer_desenhar_interface(
    SDL_Renderer *renderer,
    int valor,
    const char *mensagem,
    size_t tamanho,
    bool animando)
{
    if (!renderer)
        return;

    // Painel superior.
    retangulo(renderer, 25, 25, 950, 100,
              35, 40, 53);

    // Campo de valor.
    retangulo(renderer, 50, 55, 150, 45,
              50, 60, 80);

    // Indicador do valor inserido.
    int magnitude = valor < 0 ? -valor : valor;

    for (int i = 0; i < 4; i++)
    {
        int digito =
            (magnitude / (int)pow(10, i)) % 10;

        if (digito)
        {
            retangulo(renderer,
                      65 + i * 15,
                      72,
                      8, 13,
                      230, 235, 245);
        }
    }

    // Botões.
    const int botoes_x[] = {230, 410, 590, 770};

    for (int i = 0; i < 4; i++)
    {
        Uint8 r = animando ? 75 : 45;
        Uint8 g = animando ? 75 : 110;
        Uint8 b = animando ? 85 : 155;

        retangulo(renderer,
                  (float)botoes_x[i],
                  55,
                  150,
                  45,
                  r, g, b);
    }

    // Indicador de quantidade.
    retangulo(renderer, 50, 150, 250, 55,
              35, 45, 60);

    for (size_t i = 0; i < tamanho && i < 15; i++)
    {
        retangulo(renderer,
                  65 + (float)i * 13,
                  170,
                  8, 15,
                  90, 190, 220);
    }

    // Mensagem de estado.
    if (mensagem && mensagem[0] != '\0')
    {
        desenhar_texto(renderer, mensagem, 50, 225);
    }
}

void renderer_desenhar(
    SDL_Renderer *renderer,
    const Deque *deque,
    const Animacao *animacao,
    int valor,
    const char *mensagem)
{
    if (!renderer)
        return;

    cor(renderer, 25, 28, 36, 255);
    SDL_RenderClear(renderer);

    renderer_desenhar_interface(
        renderer,
        valor,
        mensagem,
        deque ? deque->tamanho : 0,
        animacao ? animation_ativa(animacao) : false);

    renderer_desenhar_deque(renderer, deque, animacao);

    SDL_RenderPresent(renderer);
}
