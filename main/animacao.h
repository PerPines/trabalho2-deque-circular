#ifndef ANIMACAO_H
#define ANIMACAO_H

#include <SDL3/SDL.h>
#include "deque.h"

#define LARGURA 1000
#define ALTURA 680
#define CAPACIDADE 8
#define LINHAS_HISTORICO 10
#define TAM_LINHA 32
#define DURACAO_ANIMACAO 1.2f
#define ANEL_CX 640
#define ANEL_CY 300
#define ANEL_RAIO 175
#define TAM_CAIXA 64

typedef enum
{
    OP_INSERIR_INICIO,
    OP_INSERIR_FIM,
    OP_REMOVER_INICIO,
    OP_REMOVER_FIM
} Operacao;

typedef struct
{
    int ativa;
    Operacao operacao;
    int valor;
    int posicao;
    float progresso;
} Animacao;

typedef struct
{
    Deque *deque;
    Animacao animacao;
    char entrada[3];
    int ultimo_removido;
    char historico[LINHAS_HISTORICO][TAM_LINHA];
    char msg_erro[TAM_LINHA];
    float tempo_erro;
    int pedir_captura;
    int capturas;
} Aplicativo;

typedef struct
{
    SDL_FRect area;
    const char *texto;
    Operacao operacao;
} Botao;

void registrar(Aplicativo *a, const char *fmt, ...);
void iniciar_operacao(Aplicativo *a, Operacao operacao);
void finalizar_operacao(Aplicativo *a);
void salvar_captura(Aplicativo *a, SDL_Renderer *r);
void desenhar_cena(Aplicativo *a, SDL_Renderer *r, const Botao *botoes, int qtd_botoes);
int tratar_tecla(Aplicativo *a, SDL_Keycode tecla);

#endif // ANIMACAO_H
