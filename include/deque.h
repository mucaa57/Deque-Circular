
#ifndef DEQUE_H
#define DEQUE_H

#include <stdbool.h>
#include <stddef.h>

// Estrutura de cada elemento
typedef struct No
{
    int valor;

    struct No *prox;
    struct No *ant;

} No;

// Estrutura principal do deque
typedef struct
{
    No *inicio;
    No *fim;
    size_t tamanho;

} Deque;

// Inicializacao
void deque_inicializar(Deque *deque);

// Verificacao
bool deque_vazio(const Deque *deque);
bool deque_validar(const Deque *deque);

// Insercoes
bool deque_inserir_inicio(Deque *deque, int valor);
bool deque_inserir_fim(Deque *deque, int valor);

// Remocoes
bool deque_remover_inicio(Deque *deque, int *valor);
bool deque_remover_fim(Deque *deque, int *valor);

// Gerenciamento de memoria
void deque_destruir(Deque *deque);

#endif
