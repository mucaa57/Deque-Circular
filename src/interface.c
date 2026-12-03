
#include "interface.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <math.h>

// Duracao padrao das animacoes, em segundos
#define DURACAO_ANIMACAO 0.5f

// Coordenadas dos elementos da interface
#define CAMPO_X 50
#define CAMPO_Y 55
#define CAMPO_LARGURA 150
#define CAMPO_ALTURA 45

#define BOTAO_Y 55
#define BOTAO_LARGURA 150
#define BOTAO_ALTURA 45

#define BOTAO_INSERIR_INICIO_X 230
#define BOTAO_INSERIR_FIM_X 410
#define BOTAO_REMOVER_INICIO_X 590
#define BOTAO_REMOVER_FIM_X 770

// Verifica se o clique ocorreu dentro de um retangulo
static bool dentro_retangulo(
    int x,
    int y,
    int ret_x,
    int ret_y,
    int largura,
    int altura)
{
    return (
        x >= ret_x &&
        x <= ret_x + largura &&
        y >= ret_y &&
        y <= ret_y + altura);
}

// Atualiza o valor inteiro a partir do campo de texto
static bool atualizar_valor(Interface *interface)
{
    if (interface == NULL)
        return false;

    if (interface->entrada_tamanho == 0)
    {
        interface->valor = 0;
        return true;
    }

    char *fim;
    long resultado = strtol(interface->entrada, &fim, 10);

    if (*fim != '\0' ||
        resultado < INT_MIN ||
        resultado > INT_MAX)
    {
        return false;
    }

    interface->valor = (int)resultado;

    return true;
}

// Adiciona caracteres ao campo de entrada
static void adicionar_texto(
    Interface *interface,
    const char *texto)
{
    if (interface == NULL || texto == NULL)
        return;

    for (size_t i = 0; texto[i] != '\0'; i++)
    {
        char caractere = texto[i];

        // Aceita somente numeros e sinal negativo
        bool digito = caractere >= '0' && caractere <= '9';
        bool sinal = caractere == '-' &&
                     interface->entrada_tamanho == 0;

        if (!digito && !sinal)
            continue;

        if (interface->entrada_tamanho >=
            INTERFACE_TAMANHO_ENTRADA - 1)
        {
            break;
        }

        size_t posicao = interface->entrada_tamanho;

        interface->entrada[posicao] = caractere;
        interface->entrada[posicao + 1] = '\0';

        interface->entrada_tamanho++;

        // Reverte o caractere se produzir um valor invalido
        if (!atualizar_valor(interface))
        {
            interface->entrada[posicao] = '\0';
            interface->entrada_tamanho--;
            atualizar_valor(interface);
        }
    }
}

// Remove o ultimo caractere digitado
static void remover_caractere(Interface *interface)
{
    if (interface == NULL ||
        interface->entrada_tamanho == 0)
    {
        return;
    }

    interface->entrada_tamanho--;

    interface->entrada[interface->entrada_tamanho] = '\0';

    atualizar_valor(interface);
}

// Inicia uma operacao no deque
static void iniciar_operacao(
    Interface *interface,
    Deque *deque,
    Animacao *animacao,
    TipoAnimacao tipo)
{
    if (interface == NULL || deque == NULL || animacao == NULL)
        return;

    printf("[DEBUG] Botao acionado! Tipo: %d\n", tipo);

    // Impede operacoes simultaneas
    if (animation_ativa(animacao))
    {
        interface_definir_mensagem(
            interface,
            "Aguarde a animacao atual terminar.");

        return;
    }

    // Verifica se o deque esta vazio antes de remover
    if (deque_vazio(deque) &&
        (tipo == ANIM_REMOVER_INICIO ||
         tipo == ANIM_REMOVER_FIM))
    {
        interface_definir_mensagem(
            interface,
            "Nao e possivel remover: deque vazio.");

        return;
    }

    int valor = interface->valor;

    // Inicia a animacao
    if (!animation_iniciar(
            animacao,
            tipo,
            valor,
            DURACAO_ANIMACAO))
    {
        interface_definir_mensagem(
            interface,
            "Falha ao iniciar a animacao.");

        return;
    }

    interface->animando = true;

    interface_definir_mensagem(
        interface,
        "Animacao em andamento...");

    printf(
        "[DEBUG] Animacao iniciada. Valor: %d\n",
        valor);
}

// Inicializa a interface
void interface_inicializar(Interface *interface)
{
    if (interface == NULL)
        return;

    interface->valor = 0;

    interface->entrada[0] = '\0';
    interface->entrada_tamanho = 0;

    interface->campo_ativo = false;
    interface->animando = false;

    snprintf(
        interface->mensagem,
        sizeof(interface->mensagem),
        "Aplicacao iniciada.");
}

// Define uma mensagem na interface
void interface_definir_mensagem(
    Interface *interface,
    const char *mensagem)
{
    if (interface == NULL || mensagem == NULL)
        return;

    snprintf(
        interface->mensagem,
        sizeof(interface->mensagem),
        "%s",
        mensagem);
}

// Processa os eventos da interface
void interface_processar_evento(
    Interface *interface,
    SDL_Event *evento,
    Deque *deque,
    Animacao *animacao)
{
    if (interface == NULL ||
        evento == NULL ||
        deque == NULL ||
        animacao == NULL)
    {
        return;
    }
    printf("[EVENTO] Tipo recebido: %u\n", evento->type);
    fflush(stdout);
    // Evento de clique do mouse
    if (evento->type == SDL_EVENT_MOUSE_BUTTON_DOWN)
    {
        if (evento->button.button != SDL_BUTTON_LEFT)
            return;

        int x = (int)evento->button.x;
        int y = (int)evento->button.y;

        // Campo de entrada
        if (dentro_retangulo(
                x, y,
                CAMPO_X, CAMPO_Y,
                CAMPO_LARGURA, CAMPO_ALTURA))
        {
            interface->campo_ativo = true;

            SDL_Window *janela =
                SDL_GetWindowFromID(evento->button.windowID);

            if (janela == NULL)
            {
                printf("[ERRO] Janela SDL nao encontrada: %s\n",
                       SDL_GetError());
                return;
            }

            if (!SDL_StartTextInput(janela))
            {
                printf("[ERRO] Falha ao iniciar entrada de texto: %s\n",
                       SDL_GetError());
            }
            else
            {
                printf("[OK] Entrada de texto iniciada!\n");
            }

            interface_definir_mensagem(
                interface,
                "Digite um valor inteiro.");

            return;
        }

        // Clique fora do campo encerra a entrada de texto
        if (interface->campo_ativo)
        {
            interface->campo_ativo = false;

            SDL_StopTextInput(
                SDL_GetWindowFromID(evento->button.windowID));
        }

        // Inserir no inicio
        if (dentro_retangulo(
                x, y,
                BOTAO_INSERIR_INICIO_X, BOTAO_Y,
                BOTAO_LARGURA, BOTAO_ALTURA))
        {
            iniciar_operacao(
                interface,
                deque,
                animacao,
                ANIM_INSERIR_INICIO);

            return;
        }

        // Inserir no fim
        if (dentro_retangulo(
                x, y,
                BOTAO_INSERIR_FIM_X, BOTAO_Y,
                BOTAO_LARGURA, BOTAO_ALTURA))
        {
            iniciar_operacao(
                interface,
                deque,
                animacao,
                ANIM_INSERIR_FIM);

            return;
        }

        // Remover do inicio
        if (dentro_retangulo(
                x, y,
                BOTAO_REMOVER_INICIO_X, BOTAO_Y,
                BOTAO_LARGURA, BOTAO_ALTURA))
        {
            iniciar_operacao(
                interface,
                deque,
                animacao,
                ANIM_REMOVER_INICIO);

            return;
        }

        // Remover do fim
        if (dentro_retangulo(
                x, y,
                BOTAO_REMOVER_FIM_X, BOTAO_Y,
                BOTAO_LARGURA, BOTAO_ALTURA))
        {
            iniciar_operacao(
                interface,
                deque,
                animacao,
                ANIM_REMOVER_FIM);

            return;
        }
    }

    // Evento de entrada de texto
    else if (evento->type == SDL_EVENT_TEXT_INPUT)
    {
        if (interface->campo_ativo)
        {
            printf("[TECLADO] Texto recebido: %s\n",
                   evento->text.text);

            adicionar_texto(
                interface,
                evento->text.text);

            printf("[TECLADO] Valor atual: %d\n",
                   interface->valor);
        }
    }

    // Evento de teclado
    else if (evento->type == SDL_EVENT_KEY_DOWN)
    {
        if (!interface->campo_ativo)
            return;

        // Backspace remove somente um caractere
        if (evento->key.key == SDLK_BACKSPACE)
        {
            remover_caractere(interface);
        }

        // Enter encerra a edicao
        else if (evento->key.key == SDLK_RETURN ||
                 evento->key.key == SDLK_KP_ENTER)
        {
            interface->campo_ativo = false;

            SDL_StopTextInput(
                SDL_GetWindowFromID(evento->key.windowID));

            interface_definir_mensagem(
                interface,
                "Valor confirmado.");
        }
    }
}

// Atualiza o estado da interface
void interface_atualizar(
    Interface *interface,
    Deque *deque,
    Animacao *animacao)
{
    (void)deque;

    if (interface == NULL || animacao == NULL)
        return;

    interface->animando = animation_ativa(animacao);
}
