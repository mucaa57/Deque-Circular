
#include <SDL3/SDL.h>

#include <stdio.h>
#include <stdbool.h>

#include "deque.h"
#include "animation.h"
#include "interface.h"
#include "renderer.h"

// Configuracoes da aplicacao
#define WINDOW_WIDTH 1000
#define WINDOW_HEIGHT 650

// Estado global da aplicacao
static bool executando = true;

static Deque deque;
static Animacao animacao;
static Interface interface;

// --------------------------------------------------
// CONCLUIR OPERACAO
// --------------------------------------------------

static void concluir_animacao(void)
{
    int valor = animation_valor(&animacao);

    bool sucesso = false;

    switch (animation_tipo(&animacao))
    {
    case ANIM_INSERIR_INICIO:

        sucesso = deque_inserir_inicio(&deque, valor);

        if (sucesso)
        {
            printf("Inserido no inicio: %d\n", valor);
            interface_definir_mensagem(
                &interface,
                "Elemento inserido no inicio.");
        }

        break;

    case ANIM_INSERIR_FIM:

        sucesso = deque_inserir_fim(&deque, valor);

        if (sucesso)
        {
            printf("Inserido no fim: %d\n", valor);
            interface_definir_mensagem(
                &interface,
                "Elemento inserido no fim.");
        }

        break;

    case ANIM_REMOVER_INICIO:

        sucesso = deque_remover_inicio(&deque, &valor);

        if (sucesso)
        {
            printf("Removido do inicio: %d\n", valor);
            interface_definir_mensagem(
                &interface,
                "Elemento removido do inicio.");
        }

        break;

    case ANIM_REMOVER_FIM:

        sucesso = deque_remover_fim(&deque, &valor);

        if (sucesso)
        {
            printf("Removido do fim: %d\n", valor);
            interface_definir_mensagem(
                &interface,
                "Elemento removido do fim.");
        }

        break;

    default:
        break;
    }

    if (!sucesso)
    {
        printf("Falha ao executar operacao.\n");

        interface_definir_mensagem(
            &interface,
            "Falha ao executar operacao.");

        return;
    }

    printf("Elementos no deque: %llu\n", (unsigned long long)deque.tamanho);

    if (!deque_validar(&deque))
    {
        fprintf(
            stderr,
            "ERRO: estrutura do deque inconsistente!\n");

        interface_definir_mensagem(
            &interface,
            "ERRO: deque inconsistente!");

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

static void processar_eventos(void)
{
    SDL_Event evento;

    while (SDL_PollEvent(&evento))
    {
        switch (evento.type)
        {
        case SDL_EVENT_QUIT:

            executando = false;

            break;

        case SDL_EVENT_KEY_DOWN:

            if (evento.key.key == SDLK_ESCAPE)
            {
                executando = false;
            }
            else
            {
                interface_processar_evento(
                    &interface,
                    &evento,
                    &deque,
                    &animacao);
            }

            break;

        default:

            interface_processar_evento(
                &interface,
                &evento,
                &deque,
                &animacao);

            break;
        }
    }
}

// --------------------------------------------------
// ATUALIZACAO DA APLICACAO
// --------------------------------------------------

static void atualizar(float delta_time)
{
    // Atualiza o progresso da animacao.
    if (animation_atualizar(&animacao, delta_time))
    {
        concluir_animacao();
    }

    // Atualiza o estado da interface.
    interface_atualizar(
        &interface,
        &deque,
        &animacao);
}

// --------------------------------------------------
// RENDERIZACAO
// --------------------------------------------------

static void renderizar(SDL_Renderer *renderer)
{
    renderer_desenhar(
        renderer,
        &deque,
        &animacao,
        interface.valor,
        interface.mensagem);
}

// --------------------------------------------------
// MAIN
// --------------------------------------------------

int main(void)
{
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;

    // Inicializacao da estrutura de dados.
    deque_inicializar(&deque);

    // Inicializacao do sistema de animacao.
    animation_inicializar(&animacao);

    // Inicializacao da interface.
    interface_inicializar(&interface);

    // Inicializacao da SDL3.
    if (!SDL_Init(SDL_INIT_VIDEO))
    {
        fprintf(
            stderr,
            "Erro ao inicializar SDL3: %s\n",
            SDL_GetError());

        deque_destruir(&deque);

        return 1;
    }

    // Criacao da janela e do renderizador.
    if (!SDL_CreateWindowAndRenderer(
            "Visualizador de Deque Circular",
            WINDOW_WIDTH,
            WINDOW_HEIGHT,
            SDL_WINDOW_RESIZABLE,
            &window,
            &renderer))
    {
        fprintf(
            stderr,
            "Erro ao criar janela: %s\n",
            SDL_GetError());

        SDL_Quit();
        deque_destruir(&deque);

        return 1;
    }

    // Configuracao inicial do renderizador.
    renderer_inicializar(renderer);

    // Informacoes iniciais.
    printf("\n====================================\n");
    printf("   VISUALIZADOR DE DEQUE CIRCULAR\n");
    printf("====================================\n\n");

    printf("CONTROLES:\n");
    printf("[CAMPO] Informar valor numerico\n");
    printf("[BOTAO 1] Inserir no inicio\n");
    printf("[BOTAO 2] Inserir no fim\n");
    printf("[BOTAO 3] Remover do inicio\n");
    printf("[BOTAO 4] Remover do fim\n");
    printf("[ESC] Encerrar aplicacao\n\n");

    // Controle de tempo.
    Uint64 anterior = SDL_GetTicks();

    // Loop principal.
    while (executando)
    {
        Uint64 agora = SDL_GetTicks();

        float delta_time =
            (float)(agora - anterior) / 1000.0f;

        anterior = agora;

        // Evita saltos excessivos nas animacoes.
        if (delta_time > 0.1f)
        {
            delta_time = 0.1f;
        }

        processar_eventos();

        atualizar(delta_time);

        renderizar(renderer);

        SDL_Delay(16);
    }

    // Encerramento da interface.
    SDL_StopTextInput(window);

    // Liberacao dos elementos do deque.
    deque_destruir(&deque);

    // Destruicao dos recursos SDL.
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    SDL_Quit();

    printf("\nAplicacao encerrada corretamente.\n");

    return 0;
}
