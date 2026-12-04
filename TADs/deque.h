#ifndef DEQUE_H
#define DEQUE_H

typedef struct
{
    int *dados;
    int capacidade;
    int tamanho;
    int inicio;
} Deque;

Deque *criar_deque(int capacidade);
void destruir_deque(Deque *d);
void limpar_deque(Deque *d);

int deque_cheio(const Deque *d);
int deque_vazio(const Deque *d);

int posicao_antes_inicio(const Deque *d);
int posicao_fim(const Deque *d);
int posicao_ultimo(const Deque *d);

void inserir_inicio(Deque *d, int valor);
void inserir_fim(Deque *d, int valor);
int remover_inicio(Deque *d);
int remover_fim(Deque *d);

#endif // DEQUE_H
