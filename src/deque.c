
#include "deque.h"

#include <stdlib.h>

void deque_inicializar(Deque *deque)
{
    if (deque == NULL)
        return;

    deque->inicio = NULL;
    deque->fim = NULL;
    deque->tamanho = 0;
}

bool deque_vazio(const Deque *deque)
{
    return deque == NULL || deque->tamanho == 0;
}

bool deque_inserir_inicio(Deque *deque, int valor)
{
    if (deque == NULL)
        return false;

    No *novo = malloc(sizeof(No));

    if (novo == NULL)
        return false;

    novo->valor = valor;

    if (deque_vazio(deque))
    {
        novo->prox = novo;
        novo->ant = novo;

        deque->inicio = novo;
        deque->fim = novo;
    }
    else
    {
        novo->prox = deque->inicio;
        novo->ant = deque->fim;

        deque->inicio->ant = novo;
        deque->fim->prox = novo;

        deque->inicio = novo;
    }

    deque->tamanho++;

    return true;
}

bool deque_inserir_fim(Deque *deque, int valor)
{
    if (deque == NULL)
        return false;

    No *novo = malloc(sizeof(No));

    if (novo == NULL)
        return false;

    novo->valor = valor;

    if (deque_vazio(deque))
    {
        novo->prox = novo;
        novo->ant = novo;

        deque->inicio = novo;
        deque->fim = novo;
    }
    else
    {
        novo->ant = deque->fim;
        novo->prox = deque->inicio;

        deque->fim->prox = novo;
        deque->inicio->ant = novo;

        deque->fim = novo;
    }

    deque->tamanho++;

    return true;
}

bool deque_remover_inicio(Deque *deque, int *valor)
{
    if (deque_vazio(deque))
        return false;

    No *removido = deque->inicio;

    if (valor != NULL)
        *valor = removido->valor;

    if (deque->tamanho == 1)
    {
        deque->inicio = NULL;
        deque->fim = NULL;
    }
    else
    {
        deque->inicio = removido->prox;

        deque->inicio->ant = deque->fim;
        deque->fim->prox = deque->inicio;
    }

    free(removido);
    deque->tamanho--;

    return true;
}

bool deque_remover_fim(Deque *deque, int *valor)
{
    if (deque_vazio(deque))
        return false;

    No *removido = deque->fim;

    if (valor != NULL)
        *valor = removido->valor;

    if (deque->tamanho == 1)
    {
        deque->inicio = NULL;
        deque->fim = NULL;
    }
    else
    {
        deque->fim = removido->ant;

        deque->fim->prox = deque->inicio;
        deque->inicio->ant = deque->fim;
    }

    free(removido);
    deque->tamanho--;

    return true;
}

bool deque_validar(const Deque *deque)
{
    if (deque == NULL)
        return false;

    if (deque->tamanho == 0)
        return deque->inicio == NULL && deque->fim == NULL;

    if (deque->inicio == NULL || deque->fim == NULL)
        return false;

    if (deque->inicio->ant != deque->fim ||
        deque->fim->prox != deque->inicio)
        return false;

    const No *atual = deque->inicio;

    for (size_t i = 0; i < deque->tamanho; i++)
    {
        if (atual == NULL || atual->prox == NULL ||
            atual->ant == NULL)
            return false;

        if (atual->prox->ant != atual ||
            atual->ant->prox != atual)
            return false;

        atual = atual->prox;
    }

    return atual == deque->inicio;
}

void deque_destruir(Deque *deque)
{
    if (deque == NULL)
        return;

    while (!deque_vazio(deque))
    {
        deque_remover_inicio(deque, NULL);
    }
}
