#include <stdlib.h>
#include "deque.h"

Deque *criar_deque(int capacidade)
{
    Deque *d = (Deque *)malloc(sizeof(Deque));
    if(d == NULL)
    {
        return NULL;
    }

    d->dados = (int *)malloc((size_t)capacidade * sizeof(int));
    if(d->dados == NULL)
    {
        free(d);
        return NULL;
    }

    d->capacidade = capacidade;
    d->tamanho = 0;
    d->inicio = 0;
    return d;
}

void destruir_deque(Deque *d)
{
    if(d == NULL)
    {
        return;
    }
    free(d->dados);
    free(d);
}

void limpar_deque(Deque *d)
{
    d->tamanho = 0;
    d->inicio = 0;
}

int deque_cheio(const Deque *d)
{
    return d->tamanho == d->capacidade;
}

int deque_vazio(const Deque *d)
{
    return d->tamanho == 0;
}

/* posicao que recebe um valor inserido no inicio */
int posicao_antes_inicio(const Deque *d)
{
    return (d->inicio - 1 + d->capacidade) % d->capacidade;
}

/* o FIM e a proxima posicao livre */
int posicao_fim(const Deque *d)
{
    return (d->inicio + d->tamanho) % d->capacidade;
}

/* ultima posicao ocupada */
int posicao_ultimo(const Deque *d)
{
    return (d->inicio + d->tamanho - 1) % d->capacidade;
}

void inserir_inicio(Deque *d, int valor)
{
    d->inicio = posicao_antes_inicio(d);
    *(d->dados + d->inicio) = valor;
    d->tamanho++;
}

void inserir_fim(Deque *d, int valor)
{
    *(d->dados + posicao_fim(d)) = valor;
    d->tamanho++;
}

int remover_inicio(Deque *d)
{
    int valor = *(d->dados + d->inicio);
    d->inicio = (d->inicio + 1) % d->capacidade;
    d->tamanho--;
    return valor;
}

int remover_fim(Deque *d)
{
    int valor = *(d->dados + posicao_ultimo(d));
    d->tamanho--;
    return valor;
}
