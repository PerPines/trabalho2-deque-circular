#ifndef DESENHO_H
#define DESENHO_H

#include <SDL3/SDL.h>

#define PI 3.14159265f

typedef struct
{
    float x, y;
} Ponto;

extern const SDL_Color COR_FUNDO;
extern const SDL_Color COR_PAINEL;
extern const SDL_Color COR_TEXTO;
extern const SDL_Color COR_APAGADA;
extern const SDL_Color COR_ESCURA;
extern const SDL_Color COR_VAZIA;
extern const SDL_Color COR_OCUPADA;
extern const SDL_Color COR_ELEMENTO;
extern const SDL_Color COR_INICIO;
extern const SDL_Color COR_ERRO;
extern const SDL_Color COR_AMARELA;
extern const SDL_Color COR_FIM;

void definir_cor(SDL_Renderer *r, SDL_Color c);
float limitar(float v, float minimo, float maximo);
float suavizar(float x);
void preencher_retangulo(SDL_Renderer *r, int x, int y, int w, int h);
void contorno_grosso(SDL_Renderer *r, SDL_FRect b, int espessura);
void escrever_texto(SDL_Renderer *r, int x, int y, int escala, SDL_Color c, const char *s);
int largura_texto(const char *s, int escala);
void escrever_texto_centro(SDL_Renderer *r, int cx, int cy, int escala, SDL_Color c, const char *s);
void desenhar_seta(SDL_Renderer *r, Ponto a, Ponto b, SDL_Color c);
void desenhar_circulo(SDL_Renderer *r, float cx, float cy, float raio);

#endif // DESENHO_H
