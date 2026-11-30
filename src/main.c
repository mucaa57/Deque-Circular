
#include <SDL.h>

#include "deque.h"
#include "animation.h"

#include <stdio.h>
#include <stdbool.h>

// Configuracoes da aplicacao
#define WINDOW_WIDTH 1000
#define WINDOW_HEIGHT 650

#define ANIMATION_DURATION 0.6f

// Estado global da aplicacao
static bool executando = true;

static Deque deque;
static Animacao animacao;

// --------------------------------------------------
// INICIAR OPERACAO
// --------------------------------------------------

void iniciar_operacao(TipoAnimacao tipo, int valor)
{
    if (animation_ativa(&animacao))
    {
        printf("Aguarde a animacao atual terminar.\n");
        return;
    }

    if ((tipo == ANIM_REMOVER_INICIO ||
         tipo == ANIM_REMOVER_FIM) &&
        deque_vazio(&deque))
    {
        printf("Nao e possivel remover: deque vazio.\n");
        return;
    }

    if (animation_iniciar(
            &animacao,
            tipo,
            valor,
            ANIMATION_DURATION))
    {
        printf("Animacao iniciada. Tipo: %d\n", tipo);
    }
}

// --------------------------------------------------
// CONCLUIR OPERACAO
// --------------------------------------------------

void concluir_animacao(void)
{
    int valor = animation_valor(&animacao);

    bool sucesso = false;

    switch (animation_tipo(&animacao))
    {
    case ANIM_INSERIR_INICIO:

        sucesso = deque_inserir_inicio(&deque, valor);

        if (sucesso)
            printf("Inserido no inicio: %d\n", valor);

        break;

    case ANIM_INSERIR_FIM:

        sucesso = deque_inserir_fim(&deque, valor);

        if (sucesso)
            printf("Inserido no fim: %d\n", valor);

        break;

    case ANIM_REMOVER_INICIO:

        sucesso = deque_remover_inicio(&deque, &valor);

        if (sucesso)
            printf("Removido do inicio: %d\n", valor);

        break;

    case ANIM_REMOVER_FIM:

        sucesso = deque_remover_fim(&deque, &valor);

        if (sucesso)
            printf("Removido do fim: %d\n", valor);

        break;

    default:
        break;
    }

    if (!sucesso)
    {
        printf("Falha ao executar operacao.\n");
        return;
    }

    printf("Elementos no deque: %zu\n", deque.tamanho);

    if (!deque_validar(&deque))
    {
        fprintf(stderr, "ERRO: estrutura do deque inconsistente!\n");

        executando = false;
    }
    else
    {
        printf("Integridade dos ponteiros: OK\n\n");
    }
}

// --------------------------------------------------
// PROCESSAMENTO DE EVENTOS
// --------------------------------------------------

void processar_eventos(SDL_Event *evento)
{
    while (SDL_PollEvent(evento))
    {
        switch (evento->type)
        {
        case SDL_EVENT_QUIT:

            executando = false;

            break;

        case SDL_EVENT_KEY_DOWN:

            switch (evento->key.key)
            {
            case SDLK_ESCAPE:

                executando = false;

                break;

            case SDLK_1:

                iniciar_operacao(
                    ANIM_INSERIR_INICIO, 10);

                break;

            case SDLK_2:

                iniciar_operacao(
                    ANIM_INSERIR_FIM, 20);

                break;

            case SDLK_3:

                iniciar_operacao(
                    ANIM_REMOVER_INICIO, 0);

                break;

            case SDLK_4:

                iniciar_operacao(
                    ANIM_REMOVER_FIM, 0);

                break;

            default:
                break;
            }

            break;

        default:
            break;
        }
    }
}

// --------------------------------------------------
// ATUALIZACAO DA APLICACAO
// --------------------------------------------------

void atualizar(float delta_time)
{
    if (animation_atualizar(&animacao, delta_time))
    {
        concluir_animacao();
    }
}

// --------------------------------------------------
// RENDERIZACAO TEMPORARIA
// --------------------------------------------------

void renderizar(SDL_Renderer *renderer)
{
    SDL_SetRenderDrawColor(
        renderer,
        25, 28, 36, 255);

    SDL_RenderClear(renderer);

    // Futuramente:
    // renderer_desenhar_deque(renderer, &deque);
    // renderer_desenhar_animacao(renderer, &animacao);

    SDL_RenderPresent(renderer);
}

// --------------------------------------------------
// MAIN
// --------------------------------------------------

int main(void)
{
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;

    SDL_Event evento;

    // Inicializacao do deque
    deque_inicializar(&deque);

    // Inicializacao da animacao
    animation_inicializar(&animacao);

    // Inicializacao da SDL3
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        fprintf(stderr,
                "Erro ao inicializar SDL3: %s\n",
                SDL_GetError());

        return 1;
    }

    // Criacao da janela e renderer
    if (!SDL_CreateWindowAndRenderer(
            "Visualizador de Deque Circular",
            WINDOW_WIDTH,
            WINDOW_HEIGHT,
            SDL_WINDOW_RESIZABLE,
            &window,
            &renderer))
    {
        fprintf(stderr,
                "Erro ao criar janela: %s\n",
                SDL_GetError());

        SDL_Quit();

        return 1;
    }

    printf("\n====================================\n");
    printf("   VISUALIZADOR DE DEQUE CIRCULAR\n");
    printf("====================================\n\n");

    printf("CONTROLES:\n");
    printf("[1] Inserir no inicio\n");
    printf("[2] Inserir no fim\n");
    printf("[3] Remover do inicio\n");
    printf("[4] Remover do fim\n");
    printf("[ESC] Encerrar aplicacao\n\n");

    // Controle de tempo
    Uint64 anterior = SDL_GetTicks();

    // Loop principal
    while (executando)
    {
        Uint64 agora = SDL_GetTicks();

        float delta_time =
            (float)(agora - anterior) / 1000.0f;

        anterior = agora;

        processar_eventos(&evento);

        atualizar(delta_time);

        renderizar(renderer);

        SDL_Delay(16);
    }

    // Liberacao de memoria
    deque_destruir(&deque);

    // Encerramento da SDL3
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();

    printf("\nAplicacao encerrada corretamente.\n");

    return 0;
}
