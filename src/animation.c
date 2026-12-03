
#include "animation.h"

#include <stddef.h>
#include <math.h>

// Inicializa o sistema de animacao
void animation_inicializar(Animacao *animacao)
{
    if (animacao == NULL)
        return;

    animacao->tipo = ANIM_NENHUMA;
    animacao->valor = 0;

    animacao->duracao = 0.0f;
    animacao->tempo = 0.0f;

    animacao->progresso = 0.0f;

    animacao->ativa = false;
}

// Inicia uma nova animacao
bool animation_iniciar(
    Animacao *animacao,
    TipoAnimacao tipo,
    int valor,
    float duracao)
{
    if (animacao == NULL)
        return false;

    if (animacao->ativa)
        return false;

    // Valida os parametros da animacao
    if (tipo == ANIM_NENHUMA ||
        !isfinite(duracao) ||
        duracao <= 0.0f)
    {
        return false;
    }

    animacao->tipo = tipo;
    animacao->valor = valor;

    animacao->duracao = duracao;
    animacao->tempo = 0.0f;

    animacao->progresso = 0.0f;

    animacao->ativa = true;

    return true;
}

// Atualiza o progresso da animacao
// Retorna true quando a animacao termina
bool animation_atualizar(
    Animacao *animacao,
    float delta_time)
{
    if (animacao == NULL || !animacao->ativa)
        return false;

    // Impede valores de tempo invalidos
    if (!isfinite(delta_time) || delta_time < 0.0f)
        return false;

    animacao->tempo += delta_time;

    // Calcula o progresso entre 0 e 1
    animacao->progresso =
        animacao->tempo / animacao->duracao;

    // Limita o progresso ao intervalo permitido
    if (animacao->progresso >= 1.0f)
    {
        animacao->progresso = 1.0f;
        animacao->tempo = animacao->duracao;

        animacao->ativa = false;

        return true;
    }

    return false;
}

// Consulta se existe uma animacao ativa
bool animation_ativa(const Animacao *animacao)
{
    return animacao != NULL && animacao->ativa;
}

// Retorna o progresso atual
float animation_progresso(const Animacao *animacao)
{
    if (animacao == NULL)
        return 0.0f;

    return animacao->progresso;
}

// Retorna o tipo de animacao
TipoAnimacao animation_tipo(const Animacao *animacao)
{
    if (animacao == NULL)
        return ANIM_NENHUMA;

    return animacao->tipo;
}

// Retorna o valor associado a animacao
int animation_valor(const Animacao *animacao)
{
    if (animacao == NULL)
        return 0;

    return animacao->valor;
}

// Cancela a animacao atual
void animation_cancelar(Animacao *animacao)
{
    if (animacao == NULL)
        return;

    animacao->ativa = false;
    animacao->tipo = ANIM_NENHUMA;

    animacao->tempo = 0.0f;
    animacao->progresso = 0.0f;
    animacao->duracao = 0.0f;
    animacao->valor = 0;
}
