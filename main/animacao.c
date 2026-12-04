#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "animacao.h"
#include "desenho.h"

/* posicao (pode ser fracionaria) de uma casa do vetor no anel */
Ponto ponto_no_anel(float pos, float raio)
{
    float a = -PI / 2.0f + 2.0f * PI * pos / (float)CAPACIDADE;
    Ponto p;
    p.x = (float)ANEL_CX + cosf(a) * raio;
    p.y = (float)ANEL_CY + sinf(a) * raio;
    return p;
}

static const Ponto POS_ENTRADA = {74.0f, 236.0f};
static const Ponto POS_SAIDA = {74.0f, 346.0f};

void registrar(Aplicativo *a, const char *fmt, ...)
{
    va_list ap;
    memmove(a->historico[0], a->historico[1], (size_t)(LINHAS_HISTORICO - 1) * TAM_LINHA);
    va_start(ap, fmt);
    vsnprintf(a->historico[LINHAS_HISTORICO - 1], TAM_LINHA, fmt, ap);
    va_end(ap);
    printf("%s\n", a->historico[LINHAS_HISTORICO - 1]);
    fflush(stdout);
}

static void erro(Aplicativo *a, const char *msg)
{
    snprintf(a->msg_erro, TAM_LINHA, "%s", msg);
    a->tempo_erro = 1.5f;
    registrar(a, "%s", msg);
}

static int valor_digitado(const Aplicativo *a)
{
    if(a->entrada[0] == '\0')
    {
        return 1 + rand() % 99;
    }
    return atoi(a->entrada);
}

void iniciar_operacao(Aplicativo *a, Operacao operacao)
{
    Deque *d = a->deque;
    int insercao = (operacao == OP_INSERIR_INICIO || operacao == OP_INSERIR_FIM);

    if(a->animacao.ativa)
    {
        return;
    }
    if(insercao && deque_cheio(d))
    {
        erro(a, "ERRO: DEQUE CHEIO");
        return;
    }
    if(!insercao && deque_vazio(d))
    {
        erro(a, "ERRO: DEQUE VAZIO");
        return;
    }

    a->animacao.ativa = 1;
    a->animacao.operacao = operacao;
    a->animacao.progresso = 0.0f;

    switch(operacao)
    {
    case OP_INSERIR_INICIO:
        a->animacao.posicao = posicao_antes_inicio(d);
        a->animacao.valor = valor_digitado(a);
        break;
    case OP_INSERIR_FIM:
        a->animacao.posicao = posicao_fim(d);
        a->animacao.valor = valor_digitado(a);
        break;
    case OP_REMOVER_INICIO:
        a->animacao.posicao = d->inicio;
        a->animacao.valor = *(d->dados + a->animacao.posicao);
        break;
    case OP_REMOVER_FIM:
        a->animacao.posicao = posicao_ultimo(d);
        a->animacao.valor = *(d->dados + a->animacao.posicao);
        break;
    }
    a->entrada[0] = '\0';
}

/* so aqui a estrutura e alterada, quando a animacao termina */
void finalizar_operacao(Aplicativo *a)
{
    Deque *d = a->deque;
    Animacao *n = &a->animacao;

    switch(n->operacao)
    {
    case OP_INSERIR_INICIO:
        inserir_inicio(d, n->valor);
        registrar(a, "INSERIU %d NO INICIO", n->valor);
        break;
    case OP_INSERIR_FIM:
        inserir_fim(d, n->valor);
        registrar(a, "INSERIU %d NO FIM", n->valor);
        break;
    case OP_REMOVER_INICIO:
        a->ultimo_removido = remover_inicio(d);
        registrar(a, "REMOVEU %d DO INICIO", a->ultimo_removido);
        break;
    case OP_REMOVER_FIM:
        a->ultimo_removido = remover_fim(d);
        registrar(a, "REMOVEU %d DO FIM", a->ultimo_removido);
        break;
    }
    n->ativa = 0;
}

void salvar_captura(Aplicativo *a, SDL_Renderer *r)
{
    char name[64];
    SDL_Surface *s = SDL_RenderReadPixels(r, NULL);

    if(!s)
    {
        return;
    }
    snprintf(name, sizeof name, "captura_%03d.bmp", ++a->capturas);
    if(SDL_SaveBMP(s, name))
    {
        printf("Captura salva: %s\n", name);
    }
    SDL_DestroySurface(s);
}

static void desenhar_marcador(SDL_Renderer *r, float pos, const char *texto, int interno, SDL_Color c)
{
    Ponto a, b, l;
    if(interno)
    {
        a = ponto_no_anel(pos, ANEL_RAIO - 58);
        b = ponto_no_anel(pos, ANEL_RAIO - 38);
        l = ponto_no_anel(pos, ANEL_RAIO - 92);
    }
    else
    {
        a = ponto_no_anel(pos, ANEL_RAIO + 62);
        b = ponto_no_anel(pos, ANEL_RAIO + 40);
        l = ponto_no_anel(pos, ANEL_RAIO + 80);
    }
    desenhar_seta(r, a, b, c);
    escrever_texto_centro(r, (int)l.x, (int)l.y, 2, c, texto);
}

void desenhar_cena(Aplicativo *a, SDL_Renderer *r, const Botao *botoes, int qtd_botoes)
{
    const Deque *d = a->deque;
    const Animacao *an = &a->animacao;
    char buf[48];
    int i;

    definir_cor(r, COR_FUNDO);
    SDL_RenderClear(r);

    definir_cor(r, COR_PAINEL);
    preencher_retangulo(r, 10, 10, 290, 660);
    escrever_texto(r, 24, 24, 3, COR_TEXTO, "DEQUE CIRCULAR");
    escrever_texto(r, 24, 58, 2, COR_APAGADA, "SDL3 EM C");

    snprintf(buf, sizeof buf, "TAMANHO: %d/%d", d->tamanho, d->capacidade);
    escrever_texto(r, 24, 96, 2, COR_TEXTO, buf);
    snprintf(buf, sizeof buf, "INICIO: %d", d->inicio);
    escrever_texto(r, 24, 118, 2, COR_INICIO, buf);
    snprintf(buf, sizeof buf, "FIM: %d", (d->inicio + d->tamanho) % d->capacidade);
    escrever_texto(r, 24, 140, 2, COR_FIM, buf);

    escrever_texto(r, 24, 180, 2, COR_APAGADA, "ENTRADA");
    definir_cor(r, COR_VAZIA);
    preencher_retangulo(r, 24, 204, 100, 64);
    if(a->entrada[0])
    {
        escrever_texto_centro(r, 74, 236, 3, COR_TEXTO, a->entrada);
    }
    else
    {
        escrever_texto_centro(r, 74, 236, 2, COR_APAGADA, "ALEAT.");
    }
    escrever_texto(r, 134, 222, 1, COR_APAGADA, "DIGITE");
    escrever_texto(r, 134, 234, 1, COR_APAGADA, "0 A 99");

    escrever_texto(r, 24, 290, 2, COR_APAGADA, "SAIDA");
    definir_cor(r, COR_VAZIA);
    preencher_retangulo(r, 24, 314, 100, 64);
    if(a->ultimo_removido >= 0)
    {
        snprintf(buf, sizeof buf, "%d", a->ultimo_removido);
        escrever_texto_centro(r, 74, 346, 3, COR_TEXTO, buf);
    }
    else
    {
        escrever_texto_centro(r, 74, 346, 3, COR_APAGADA, "-");
    }

    escrever_texto(r, 24, 400, 2, COR_APAGADA, "HISTORICO");
    for(i = 0; i < LINHAS_HISTORICO; i++)
    {
        SDL_Color c = (i == LINHAS_HISTORICO - 1) ? COR_TEXTO : COR_APAGADA;
        if(strncmp(a->historico[i], "ERRO", 4) == 0)
        {
            c = COR_ERRO;
        }
        escrever_texto(r, 24, 424 + i * 20, 2, c, a->historico[i]);
    }

    definir_cor(r, COR_VAZIA);
    desenhar_circulo(r, (float)ANEL_CX, (float)ANEL_CY, (float)ANEL_RAIO);

    for(i = 0; i < d->capacidade; i++)
    {
        Ponto p = ponto_no_anel((float)i, (float)ANEL_RAIO);
        int ocupada = ((i - d->inicio + d->capacidade) % d->capacidade) < d->tamanho;
        SDL_FRect b = {p.x - TAM_CAIXA / 2.0f, p.y - TAM_CAIXA / 2.0f, (float)TAM_CAIXA, (float)TAM_CAIXA};

        definir_cor(r, ocupada ? COR_OCUPADA : COR_VAZIA);
        SDL_RenderFillRect(r, &b);

        if(an->ativa && an->posicao == i)
        {
            int insercao = (an->operacao == OP_INSERIR_INICIO || an->operacao == OP_INSERIR_FIM);
            float pulso = 0.5f + 0.5f * sinf(an->progresso * 22.0f);
            SDL_Color hc = insercao ? COR_AMARELA : COR_ERRO;
            hc.a = 255;
            definir_cor(r, hc);
            contorno_grosso(r, b, 2 + (int)(pulso * 2.0f));
        }

        if(ocupada)
        {
            snprintf(buf, sizeof buf, "%d", *(d->dados + i));
            escrever_texto_centro(r, (int)p.x, (int)p.y + 4, 3, COR_TEXTO, buf);
        }
        snprintf(buf, sizeof buf, "%d", i);
        escrever_texto(r, (int)b.x + 4, (int)b.y + 4, 1, ocupada ? COR_TEXTO : COR_APAGADA, buf);
    }

    {
        float pos_inicio = (float)d->inicio;
        float pos_fim = (float)((d->inicio + d->tamanho) % d->capacidade);
        if(an->ativa)
        {
            float e = suavizar(limitar((an->progresso - 0.5f) / 0.5f, 0.0f, 1.0f));
            switch(an->operacao)
            {
            case OP_INSERIR_INICIO:
                pos_inicio -= e;
                break;
            case OP_REMOVER_INICIO:
                pos_inicio += e;
                break;
            case OP_INSERIR_FIM:
                pos_fim += e;
                break;
            case OP_REMOVER_FIM:
                pos_fim -= e;
                break;
            }
        }
        desenhar_marcador(r, pos_inicio, "INICIO", 1, COR_INICIO);
        desenhar_marcador(r, pos_fim, "FIM", 0, COR_FIM);
    }

    snprintf(buf, sizeof buf, "%d/%d", d->tamanho, d->capacidade);
    escrever_texto_centro(r, ANEL_CX, ANEL_CY, 4, COR_APAGADA, buf);

    if(an->ativa)
    {
        int insercao = (an->operacao == OP_INSERIR_INICIO || an->operacao == OP_INSERIR_FIM);
        Ponto sp = ponto_no_anel((float)an->posicao, (float)ANEL_RAIO);
        Ponto from = insercao ? POS_ENTRADA : sp;
        Ponto to = insercao ? sp : POS_SAIDA;
        float k = suavizar(limitar((an->progresso - 0.3f) / 0.7f, 0.0f, 1.0f));
        float px = from.x + (to.x - from.x) * k;
        float py = from.y + (to.y - from.y) * k;
        SDL_FRect tb = {px - 28.0f, py - 28.0f, 56.0f, 56.0f};

        definir_cor(r, COR_ELEMENTO);
        SDL_RenderFillRect(r, &tb);
        snprintf(buf, sizeof buf, "%d", an->valor);
        escrever_texto_centro(r, (int)px, (int)py, 3, COR_ESCURA, buf);
    }

    if(a->tempo_erro > 0.0f)
    {
        escrever_texto_centro(r, ANEL_CX, 572, 2, COR_ERRO, a->msg_erro);
    }

    for(i = 0; i < qtd_botoes; i++)
    {
        definir_cor(r, an->ativa ? COR_VAZIA : COR_OCUPADA);
        SDL_RenderFillRect(r, &botoes[i].area);
        escrever_texto_centro(r, (int)(botoes[i].area.x + botoes[i].area.w / 2.0f),
                              (int)(botoes[i].area.y + botoes[i].area.h / 2.0f), 2,
                              an->ativa ? COR_APAGADA : COR_TEXTO, botoes[i].texto);
    }
    escrever_texto(r, 330, 642, 2, COR_APAGADA, "VALOR: DIGITE 0-99 (VAZIO=ALEATORIO)");
    escrever_texto(r, 330, 658, 2, COR_APAGADA, "C=LIMPAR  P=CAPTURA BMP  ESC=SAIR");
}

int tratar_tecla(Aplicativo *a, SDL_Keycode k)
{
    char c = 0;
    size_t n;

    if(k == SDLK_ESCAPE)
    {
        return 1;
    }

    if(k >= SDLK_0 && k <= SDLK_9)
    {
        c = (char)('0' + (k - SDLK_0));
    }
    else if(k >= SDLK_KP_1 && k <= SDLK_KP_9)
    {
        c = (char)('1' + (k - SDLK_KP_1));
    }
    else if(k == SDLK_KP_0)
    {
        c = '0';
    }

    if(c)
    {
        n = strlen(a->entrada);
        if(n < 2)
        {
            a->entrada[n] = c;
            a->entrada[n + 1] = '\0';
        }
        return 0;
    }

    switch(k)
    {
    case SDLK_BACKSPACE:
        n = strlen(a->entrada);
        if(n > 0)
        {
            a->entrada[n - 1] = '\0';
        }
        break;
    case SDLK_Q:
        iniciar_operacao(a, OP_INSERIR_INICIO);
        break;
    case SDLK_W:
        iniciar_operacao(a, OP_INSERIR_FIM);
        break;
    case SDLK_A:
        iniciar_operacao(a, OP_REMOVER_INICIO);
        break;
    case SDLK_S:
        iniciar_operacao(a, OP_REMOVER_FIM);
        break;
    case SDLK_P:
        a->pedir_captura = 1;
        break;
    case SDLK_C:
        if(!a->animacao.ativa)
        {
            limpar_deque(a->deque);
            a->ultimo_removido = -1;
            registrar(a, "LIMPOU O DEQUE");
        }
        break;
    default:
        break;
    }
    return 0;
}
