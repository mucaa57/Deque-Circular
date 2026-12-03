
#include "renderer.h"

#include <SDL3_ttf/SDL_ttf.h>

#include <stdio.h>
#include <string.h>
#include <stdbool.h>

/* =====================================================
   CONFIGURACOES VISUAIS
   ===================================================== */

#define NODE_WIDTH 76.0f
#define NODE_HEIGHT 54.0f
#define NODE_GAP 30.0f

#define PANEL_X 25.0f
#define PANEL_Y 20.0f

/* =====================================================
   FONTES
   ===================================================== */

static TTF_Font *fonte_pequena = NULL;
static TTF_Font *fonte_media = NULL;
static TTF_Font *fonte_grande = NULL;

static bool ttf_inicializado = false;

/* =====================================================
   PALETA DE CORES
   ===================================================== */

static const SDL_Color COR_TEXTO = {235, 240, 248, 255};
static const SDL_Color COR_SECUNDARIA = {160, 175, 195, 255};
static const SDL_Color COR_DESTAQUE = {80, 190, 230, 255};
static const SDL_Color COR_VERDE = {100, 210, 160, 255};
static const SDL_Color COR_VERMELHA = {235, 110, 110, 255};

static void cor(
    SDL_Renderer *renderer,
    Uint8 r,
    Uint8 g,
    Uint8 b,
    Uint8 a)
{
    SDL_SetRenderDrawColor(renderer, r, g, b, a);
}

static void retangulo(
    SDL_Renderer *renderer,
    float x,
    float y,
    float w,
    float h,
    Uint8 r,
    Uint8 g,
    Uint8 b)
{
    SDL_FRect rect = {x, y, w, h};

    cor(renderer, r, g, b, 255);
    SDL_RenderFillRect(renderer, &rect);
}

static void borda_retangulo(
    SDL_Renderer *renderer,
    float x,
    float y,
    float w,
    float h,
    Uint8 r,
    Uint8 g,
    Uint8 b)
{
    SDL_FRect rect = {x, y, w, h};

    cor(renderer, r, g, b, 255);
    SDL_RenderRect(renderer, &rect);
}

static void linha(
    SDL_Renderer *renderer,
    float x1,
    float y1,
    float x2,
    float y2,
    Uint8 r,
    Uint8 g,
    Uint8 b)
{
    cor(renderer, r, g, b, 255);
    SDL_RenderLine(renderer, x1, y1, x2, y2);
}

/* =====================================================
   RENDERIZACAO DE TEXTO
   ===================================================== */

static void desenhar_texto(
    SDL_Renderer *renderer,
    TTF_Font *fonte,
    const char *texto,
    float x,
    float y,
    SDL_Color cor_texto)
{
    if (!renderer || !fonte || !texto || texto[0] == '\0')
        return;

    SDL_Surface *superficie = TTF_RenderText_Blended(
        fonte,
        texto,
        strlen(texto),
        cor_texto);

    if (!superficie)
        return;

    SDL_Texture *textura =
        SDL_CreateTextureFromSurface(renderer, superficie);

    if (!textura)
    {
        SDL_DestroySurface(superficie);
        return;
    }

    SDL_FRect destino = {
        x,
        y,
        (float)superficie->w,
        (float)superficie->h};

    SDL_RenderTexture(renderer, textura, NULL, &destino);

    SDL_DestroyTexture(textura);
    SDL_DestroySurface(superficie);
}

static void desenhar_texto_centralizado(
    SDL_Renderer *renderer,
    TTF_Font *fonte,
    const char *texto,
    float centro_x,
    float y,
    SDL_Color cor_texto)
{
    if (!renderer || !fonte || !texto)
        return;

    int largura = 0;
    int altura = 0;

    if (!TTF_GetStringSize(
            fonte,
            texto,
            strlen(texto),
            &largura,
            &altura))
    {
        return;
    }

    desenhar_texto(
        renderer,
        fonte,
        texto,
        centro_x - largura / 2.0f,
        y,
        cor_texto);
}

/* =====================================================
   INICIALIZACAO E ENCERRAMENTO
   ===================================================== */

void renderer_inicializar(SDL_Renderer *renderer)
{
    if (!renderer)
        return;

    cor(renderer, 25, 28, 36, 255);

    if (!TTF_Init())
    {
        SDL_Log("Erro ao inicializar SDL_ttf: %s", SDL_GetError());
        return;
    }

    ttf_inicializado = true;

    const char *caminhos[] = {
        "assets/fonts/DejaVuSans.ttf",
        "C:/Windows/Fonts/arial.ttf"};

    const char *caminho_fonte = NULL;

    for (size_t i = 0; i < sizeof(caminhos) / sizeof(caminhos[0]); i++)
    {
        FILE *arquivo = fopen(caminhos[i], "rb");

        if (arquivo)
        {
            fclose(arquivo);
            caminho_fonte = caminhos[i];
            break;
        }
    }

    if (!caminho_fonte)
    {
        SDL_Log("Fonte nao encontrada. Verifique assets/fonts/DejaVuSans.ttf");
        return;
    }

    fonte_pequena = TTF_OpenFont(caminho_fonte, 13.0f);
    fonte_media = TTF_OpenFont(caminho_fonte, 17.0f);
    fonte_grande = TTF_OpenFont(caminho_fonte, 23.0f);

    if (!fonte_pequena || !fonte_media || !fonte_grande)
    {
        SDL_Log("Erro ao carregar fontes: %s", SDL_GetError());
    }
}

void renderer_encerrar(void)
{
    if (fonte_pequena)
    {
        TTF_CloseFont(fonte_pequena);
        fonte_pequena = NULL;
    }

    if (fonte_media)
    {
        TTF_CloseFont(fonte_media);
        fonte_media = NULL;
    }

    if (fonte_grande)
    {
        TTF_CloseFont(fonte_grande);
        fonte_grande = NULL;
    }

    if (ttf_inicializado)
    {
        TTF_Quit();
        ttf_inicializado = false;
    }
}

/* =====================================================
   SETAS
   ===================================================== */

static void desenhar_seta(
    SDL_Renderer *renderer,
    float x,
    float y,
    int direcao,
    Uint8 r,
    Uint8 g,
    Uint8 b)
{
    linha(renderer, x, y, x - 7 * direcao, y - 5, r, g, b);
    linha(renderer, x, y, x - 7 * direcao, y + 5, r, g, b);
}

/* =====================================================
   NOS DO DEQUE
   ===================================================== */

static void desenhar_no(
    SDL_Renderer *renderer,
    float x,
    float y,
    int valor,
    bool inicio,
    bool fim)
{
    /* Corpo do no */
    retangulo(
        renderer,
        x,
        y,
        NODE_WIDTH,
        NODE_HEIGHT,
        45,
        55,
        75);

    /* Borda */
    SDL_Color cor_borda = COR_DESTAQUE;

    if (inicio && fim)
        cor_borda = COR_VERDE;
    else if (inicio)
        cor_borda = COR_VERDE;
    else if (fim)
        cor_borda = COR_VERMELHA;

    borda_retangulo(
        renderer,
        x,
        y,
        NODE_WIDTH,
        NODE_HEIGHT,
        cor_borda.r,
        cor_borda.g,
        cor_borda.b);

    /* Valor real armazenado */
    char texto_valor[32];

    snprintf(texto_valor, sizeof(texto_valor), "%d", valor);

    desenhar_texto_centralizado(
        renderer,
        fonte_grande,
        texto_valor,
        x + NODE_WIDTH / 2.0f,
        y + 13,
        COR_TEXTO);

    /* Identificacao do no */
    desenhar_texto_centralizado(
        renderer,
        fonte_pequena,
        "NO",
        x + NODE_WIDTH / 2.0f,
        y + NODE_HEIGHT + 5,
        COR_SECUNDARIA);

    if (inicio)
    {
        desenhar_texto_centralizado(
            renderer,
            fonte_pequena,
            "INICIO",
            x + NODE_WIDTH / 2.0f,
            y - 22,
            COR_VERDE);
    }

    if (fim)
    {
        desenhar_texto_centralizado(
            renderer,
            fonte_pequena,
            "FIM",
            x + NODE_WIDTH / 2.0f,
            y + NODE_HEIGHT + 19,
            COR_VERMELHA);
    }
}

/* =====================================================
   DESENHO DO DEQUE
   ===================================================== */

void renderer_desenhar_deque(
    SDL_Renderer *renderer,
    const Deque *deque,
    const Animacao *animacao)
{
    (void)animacao;

    if (!renderer || !deque)
        return;

    desenhar_texto(
        renderer,
        fonte_media,
        "ESTRUTURA DO DEQUE CIRCULAR",
        50,
        220,
        COR_TEXTO);

    if (deque->tamanho == 0)
    {
        desenhar_texto_centralizado(
            renderer,
            fonte_media,
            "Deque vazio - insira um elemento para comecar",
            WINDOW_WIDTH / 2.0f,
            310,
            COR_SECUNDARIA);

        return;
    }

    float total =
        deque->tamanho * NODE_WIDTH +
        (deque->tamanho - 1) * NODE_GAP;

    float inicio_x = (WINDOW_WIDTH - total) / 2.0f;
    float y = 300.0f;

    No *atual = deque->inicio;

    for (size_t i = 0; i < deque->tamanho; i++)
    {
        if (!atual)
            break;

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

    /* Ligacoes entre os nos */
    if (deque->tamanho > 1)
    {
        for (size_t i = 0; i < deque->tamanho - 1; i++)
        {
            float x1 = inicio_x + i * (NODE_WIDTH + NODE_GAP);
            float x2 = x1 + NODE_WIDTH + NODE_GAP;

            /* Ligacao prox */
            linha(
                renderer,
                x1 + NODE_WIDTH,
                y + 17,
                x2,
                y + 17,
                80,
                190,
                230);

            desenhar_seta(
                renderer,
                x2 - 3,
                y + 17,
                1,
                80,
                190,
                230);

            /* Ligacao ant */
            linha(
                renderer,
                x2,
                y + 39,
                x1 + NODE_WIDTH,
                y + 39,
                230,
                170,
                80);

            desenhar_seta(
                renderer,
                x1 + NODE_WIDTH + 3,
                y + 39,
                -1,
                230,
                170,
                80);
        }

        /* Fechamento circular superior */
        float primeiro = inicio_x + NODE_WIDTH / 2.0f;
        float ultimo = inicio_x + total - NODE_WIDTH / 2.0f;

        linha(renderer, primeiro, y, primeiro, y - 75,
              80, 190, 230);

        linha(renderer, primeiro, y - 75, ultimo, y - 75,
              80, 190, 230);

        linha(renderer, ultimo, y - 75, ultimo, y,
              80, 190, 230);

        /* Fechamento circular inferior */
        linha(renderer, ultimo, y + NODE_HEIGHT,
              ultimo, y + 85, 230, 170, 80);

        linha(renderer, ultimo, y + 85,
              primeiro, y + 85, 230, 170, 80);

        linha(renderer, primeiro, y + 85,
              primeiro, y + NODE_HEIGHT, 230, 170, 80);
    }
}

/* =====================================================
   INTERFACE
   ===================================================== */

void renderer_desenhar_interface(
    SDL_Renderer *renderer,
    int valor,
    const char *mensagem,
    size_t tamanho,
    bool animando)
{
    if (!renderer)
        return;

    /* Painel principal */
    retangulo(
        renderer,
        PANEL_X,
        PANEL_Y,
        950,
        155,
        35,
        40,
        53);

    desenhar_texto(
        renderer,
        fonte_media,
        "VISUALIZADOR DE DEQUE CIRCULAR",
        50,
        30,
        COR_TEXTO);

    /* Campo de entrada */
    desenhar_texto(
        renderer,
        fonte_pequena,
        "VALOR DE ENTRADA",
        50,
        50,
        COR_SECUNDARIA);

    retangulo(renderer, 50, 70, 150, 45, 50, 60, 80);

    borda_retangulo(
        renderer,
        50,
        70,
        150,
        45,
        80,
        190,
        230);

    char texto_valor[32];

    snprintf(texto_valor, sizeof(texto_valor), "%d", valor);

    desenhar_texto(
        renderer,
        fonte_grande,
        texto_valor,
        62,
        79,
        COR_TEXTO);

    /* Botoes */
    const int botoes_x[] = {230, 410, 590, 770};

    const char *titulos[] = {
        "BOTAO 1",
        "BOTAO 2",
        "BOTAO 3",
        "BOTAO 4"};

    const char *descricoes[] = {
        "Inserir inicio",
        "Inserir fim",
        "Remover inicio",
        "Remover fim"};

    for (int i = 0; i < 4; i++)
    {
        Uint8 r = animando ? 65 : 45;
        Uint8 g = animando ? 65 : 100;
        Uint8 b = animando ? 75 : 145;

        if (i >= 2)
        {
            r = animando ? 85 : 115;
            g = animando ? 55 : 65;
            b = animando ? 55 : 75;
        }

        retangulo(
            renderer,
            (float)botoes_x[i],
            70,
            150,
            45,
            r,
            g,
            b);

        borda_retangulo(
            renderer,
            (float)botoes_x[i],
            70,
            150,
            45,
            110,
            125,
            150);

        desenhar_texto_centralizado(
            renderer,
            fonte_pequena,
            titulos[i],
            botoes_x[i] + 75.0f,
            75,
            COR_TEXTO);

        desenhar_texto_centralizado(
            renderer,
            fonte_pequena,
            descricoes[i],
            botoes_x[i] + 75.0f,
            93,
            COR_TEXTO);
    }

    /* Indicador de quantidade */
    retangulo(
        renderer,
        50,
        145,
        250,
        27,
        35,
        45,
        60);

    char texto_tamanho[64];

    snprintf(
        texto_tamanho,
        sizeof(texto_tamanho),
        "ELEMENTOS: %lu",
        tamanho);

    desenhar_texto(
        renderer,
        fonte_pequena,
        texto_tamanho,
        62,
        151,
        COR_TEXTO);

    /* Indicador de animacao */
    const char *estado = animando ? "OPERACAO EM ANDAMENTO" : "AGUARDANDO OPERACAO";

    desenhar_texto(
        renderer,
        fonte_pequena,
        estado,
        330,
        151,
        animando ? COR_VERDE : COR_SECUNDARIA);

    /* Mensagem de estado */
    if (mensagem && mensagem[0] != '\0')
    {
        retangulo(
            renderer,
            50,
            185,
            900,
            27,
            35,
            45,
            60);

        desenhar_texto(
            renderer,
            fonte_pequena,
            mensagem,
            62,
            191,
            COR_TEXTO);
    }
}

/* =====================================================
   RENDERIZACAO PRINCIPAL
   ===================================================== */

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

    renderer_desenhar_deque(
        renderer,
        deque,
        animacao);

    SDL_RenderPresent(renderer);
}
