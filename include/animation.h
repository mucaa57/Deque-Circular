
#ifndef ANIMATION_H
#define ANIMATION_H

#include <stdbool.h>

// Tipos de operacoes animadas
typedef enum
{
    ANIM_NENHUMA,
    ANIM_INSERIR_INICIO,
    ANIM_INSERIR_FIM,
    ANIM_REMOVER_INICIO,
    ANIM_REMOVER_FIM

} TipoAnimacao;

// Estado da animacao
typedef struct
{
    TipoAnimacao tipo;

    int valor;

    float duracao;
    float tempo;

    float progresso;

    bool ativa;

} Animacao;

// Inicializacao
void animation_inicializar(Animacao *animacao);

// Iniciar uma animacao
bool animation_iniciar(
    Animacao *animacao,
    TipoAnimacao tipo,
    int valor,
    float duracao);

// Atualizar o progresso
// Retorna true quando a animacao termina
bool animation_atualizar(
    Animacao *animacao,
    float delta_time);

// Consultar estado
bool animation_ativa(const Animacao *animacao);

float animation_progresso(const Animacao *animacao);

TipoAnimacao animation_tipo(const Animacao *animacao);

int animation_valor(const Animacao *animacao);

// Encerrar ou cancelar
void animation_cancelar(Animacao *animacao);

#endif
