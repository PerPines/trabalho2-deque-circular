#include <ctype.h>
#include <math.h>
#include <string.h>
#include <SDL3/SDL.h>
#include "desenho.h"

typedef struct
{
    char caractere;
    const char *linha[7];
} Letra;

static const Letra FONTE[] = {
    {'0', {"01110", "10001", "10011", "10101", "11001", "10001", "01110"}},
    {'1', {"00100", "01100", "00100", "00100", "00100", "00100", "01110"}},
    {'2', {"01110", "10001", "00001", "00010", "00100", "01000", "11111"}},
    {'3', {"11110", "00001", "00001", "01110", "00001", "00001", "11110"}},
    {'4', {"00010", "00110", "01010", "10010", "11111", "00010", "00010"}},
    {'5', {"11111", "10000", "11110", "00001", "00001", "10001", "01110"}},
    {'6', {"00110", "01000", "10000", "11110", "10001", "10001", "01110"}},
    {'7', {"11111", "00001", "00010", "00100", "01000", "01000", "01000"}},
    {'8', {"01110", "10001", "10001", "01110", "10001", "10001", "01110"}},
    {'9', {"01110", "10001", "10001", "01111", "00001", "00010", "01100"}},
    {'A', {"01110", "10001", "10001", "11111", "10001", "10001", "10001"}},
    {'B', {"11110", "10001", "10001", "11110", "10001", "10001", "11110"}},
    {'C', {"01110", "10001", "10000", "10000", "10000", "10001", "01110"}},
    {'D', {"11110", "10001", "10001", "10001", "10001", "10001", "11110"}},
    {'E', {"11111", "10000", "10000", "11110", "10000", "10000", "11111"}},
    {'F', {"11111", "10000", "10000", "11110", "10000", "10000", "10000"}},
    {'G', {"01110", "10001", "10000", "10111", "10001", "10001", "01111"}},
    {'H', {"10001", "10001", "10001", "11111", "10001", "10001", "10001"}},
    {'I', {"01110", "00100", "00100", "00100", "00100", "00100", "01110"}},
    {'J', {"00111", "00010", "00010", "00010", "00010", "10010", "01100"}},
    {'K', {"10001", "10010", "10100", "11000", "10100", "10010", "10001"}},
    {'L', {"10000", "10000", "10000", "10000", "10000", "10000", "11111"}},
    {'M', {"10001", "11011", "10101", "10101", "10001", "10001", "10001"}},
    {'N', {"10001", "11001", "10101", "10011", "10001", "10001", "10001"}},
    {'O', {"01110", "10001", "10001", "10001", "10001", "10001", "01110"}},
    {'P', {"11110", "10001", "10001", "11110", "10000", "10000", "10000"}},
    {'Q', {"01110", "10001", "10001", "10001", "10101", "10010", "01101"}},
    {'R', {"11110", "10001", "10001", "11110", "10100", "10010", "10001"}},
    {'S', {"01111", "10000", "10000", "01110", "00001", "00001", "11110"}},
    {'T', {"11111", "00100", "00100", "00100", "00100", "00100", "00100"}},
    {'U', {"10001", "10001", "10001", "10001", "10001", "10001", "01110"}},
    {'V', {"10001", "10001", "10001", "10001", "10001", "01010", "00100"}},
    {'W', {"10001", "10001", "10001", "10101", "10101", "10101", "01010"}},
    {'X', {"10001", "10001", "01010", "00100", "01010", "10001", "10001"}},
    {'Y', {"10001", "10001", "01010", "00100", "00100", "00100", "00100"}},
    {'Z', {"11111", "00001", "00010", "00100", "01000", "10000", "11111"}},
    {':', {"00000", "00100", "00100", "00000", "00100", "00100", "00000"}},
    {'-', {"00000", "00000", "00000", "11111", "00000", "00000", "00000"}},
    {'.', {"00000", "00000", "00000", "00000", "00000", "01100", "01100"}},
    {',', {"00000", "00000", "00000", "00000", "01100", "00100", "01000"}},
    {'/', {"00001", "00001", "00010", "00100", "01000", "10000", "10000"}},
    {'(', {"00010", "00100", "01000", "01000", "01000", "00100", "00010"}},
    {')', {"01000", "00100", "00010", "00010", "00010", "00100", "01000"}},
    {'=', {"00000", "00000", "11111", "00000", "11111", "00000", "00000"}},
    {'+', {"00000", "00100", "00100", "11111", "00100", "00100", "00000"}},
    {'_', {"00000", "00000", "00000", "00000", "00000", "00000", "11111"}},
    {'!', {"00100", "00100", "00100", "00100", "00100", "00000", "00100"}},
};

static const Letra *buscar_letra(char c)
{
    size_t i;
    for(i = 0; i < sizeof FONTE / sizeof FONTE[0]; i++)
    {
        if(FONTE[i].caractere == c)
        {
            return &FONTE[i];
        }
    }
    return NULL;
}

const SDL_Color COR_FUNDO = {24, 26, 38, 255};
const SDL_Color COR_PAINEL = {34, 38, 56, 255};
const SDL_Color COR_TEXTO = {235, 238, 245, 255};
const SDL_Color COR_APAGADA = {130, 138, 160, 255};
const SDL_Color COR_ESCURA = {30, 30, 40, 255};
const SDL_Color COR_VAZIA = {52, 58, 84, 255};
const SDL_Color COR_OCUPADA = {66, 125, 226, 255};
const SDL_Color COR_ELEMENTO = {255, 167, 38, 255};
const SDL_Color COR_INICIO = {102, 204, 120, 255};
const SDL_Color COR_ERRO = {235, 87, 87, 255};
const SDL_Color COR_AMARELA = {255, 214, 64, 255};
const SDL_Color COR_FIM = {186, 120, 235, 255};

void definir_cor(SDL_Renderer *r, SDL_Color c)
{
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
}

float limitar(float v, float lo, float hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

float suavizar(float x)
{
    return x * x * (3.0f - 2.0f * x);
}

void preencher_retangulo(SDL_Renderer *r, int x, int y, int w, int h)
{
    SDL_FRect q = {(float)x, (float)y, (float)w, (float)h};
    SDL_RenderFillRect(r, &q);
}

void contorno_grosso(SDL_Renderer *r, SDL_FRect b, int th)
{
    int i;
    for(i = 0; i < th; i++)
    {
        SDL_FRect q = {b.x - (float)i, b.y - (float)i, b.w + 2.0f * (float)i, b.h + 2.0f * (float)i};
        SDL_RenderRect(r, &q);
    }
}

void escrever_texto(SDL_Renderer *r, int x, int y, int scale, SDL_Color c, const char *s)
{
    definir_cor(r, c);
    for(; *s; s++)
    {
        const Letra *g = buscar_letra((char)toupper((unsigned char)*s));
        if(g)
        {
            int linha, coluna;
            for(linha = 0; linha < 7; linha++)
            {
                for(coluna = 0; coluna < 5; coluna++)
                {
                    if(g->linha[linha][coluna] == '1')
                    {
                        preencher_retangulo(r, x + coluna * scale, y + linha * scale, scale, scale);
                    }
                }
            }
        }
        x += 6 * scale;
    }
}

int largura_texto(const char *s, int scale)
{
    int n = (int)strlen(s);
    return n > 0 ? n * 6 * scale - scale : 0;
}

void escrever_texto_centro(SDL_Renderer *r, int cx, int cy, int scale, SDL_Color c, const char *s)
{
    escrever_texto(r, cx - largura_texto(s, scale) / 2, cy - (7 * scale) / 2, scale, c, s);
}

static void linha_grossa(SDL_Renderer *r, int x1, int y1, int x2, int y2)
{
    int dx, dy;
    for(dx = -1; dx <= 1; dx++)
    {
        for(dy = -1; dy <= 1; dy++)
        {
            SDL_RenderLine(r, (float)(x1 + dx), (float)(y1 + dy), (float)(x2 + dx), (float)(y2 + dy));
        }
    }
}

void desenhar_seta(SDL_Renderer *r, Ponto a, Ponto b, SDL_Color c)
{
    float ang = atan2f(b.y - a.y, b.x - a.x);
    definir_cor(r, c);
    linha_grossa(r, (int)a.x, (int)a.y, (int)b.x, (int)b.y);
    linha_grossa(r, (int)b.x, (int)b.y, (int)(b.x + cosf(ang + 2.6f) * 11.0f),
                 (int)(b.y + sinf(ang + 2.6f) * 11.0f));
    linha_grossa(r, (int)b.x, (int)b.y, (int)(b.x + cosf(ang - 2.6f) * 11.0f),
                 (int)(b.y + sinf(ang - 2.6f) * 11.0f));
}

void desenhar_circulo(SDL_Renderer *r, float cx, float cy, float rad)
{
    int i, n = 120;
    for(i = 0; i < n; i++)
    {
        float a1 = 2.0f * PI * (float)i / (float)n;
        float a2 = 2.0f * PI * (float)(i + 1) / (float)n;
        SDL_RenderLine(r, cx + cosf(a1) * rad, cy + sinf(a1) * rad, cx + cosf(a2) * rad, cy + sinf(a2) * rad);
    }
}
