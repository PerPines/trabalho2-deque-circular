#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <SDL3/SDL.h>
#include "animacao.h"

int main(int argc, char *argv[])
{
    Aplicativo app;
    SDL_Window *janela;
    SDL_Renderer *renderizador;
    Uint64 ultimo;
    int rodando = 1;
    Botao botoes[4] = {
        {{328, 592, 160, 40}, "Q INS INICIO", OP_INSERIR_INICIO},
        {{494, 592, 160, 40}, "W INS FIM", OP_INSERIR_FIM},
        {{660, 592, 160, 40}, "A REM INICIO", OP_REMOVER_INICIO},
        {{826, 592, 160, 40}, "S REM FIM", OP_REMOVER_FIM},
    };

    (void)argc;
    (void)argv;

    if(!SDL_Init(SDL_INIT_VIDEO))
    {
        fprintf(stderr, "Erro em SDL_Init: %s\n", SDL_GetError());
        return 1;
    }
    janela = SDL_CreateWindow("Deque Circular - SDL3", LARGURA, ALTURA, 0);
    if(!janela)
    {
        fprintf(stderr, "Erro ao criar janela: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    renderizador = SDL_CreateRenderer(janela, NULL);
    if(renderizador)
    {
        SDL_SetRenderVSync(renderizador, 1);
    }
    if(!renderizador)
    {
        fprintf(stderr, "Erro ao criar renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(janela);
        SDL_Quit();
        return 1;
    }

    memset(&app, 0, sizeof app);
    app.ultimo_removido = -1;
    srand((unsigned)time(NULL));
    app.deque = criar_deque(CAPACIDADE);
    if(!app.deque)
    {
        fprintf(stderr, "Erro: sem memoria\n");
        SDL_DestroyRenderer(renderizador);
        SDL_DestroyWindow(janela);
        SDL_Quit();
        return 1;
    }
    registrar(&app, "DEQUE CRIADO (CAP=%d)", CAPACIDADE);

    ultimo = SDL_GetTicks();
    while(rodando)
    {
        SDL_Event e;
        Uint64 agora;
        float dt;
        int i;

        while(SDL_PollEvent(&e))
        {
            if(e.type == SDL_EVENT_QUIT)
            {
                rodando = 0;
            }
            else if(e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat)
            {
                if(tratar_tecla(&app, e.key.key))
                {
                    rodando = 0;
                }
            }
            else if(e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && e.button.button == SDL_BUTTON_LEFT)
            {
                for(i = 0; i < 4; i++)
                {
                    const SDL_FRect *b = &botoes[i].area;
                    if(e.button.x >= b->x && e.button.x < b->x + b->w && e.button.y >= b->y &&
                       e.button.y < b->y + b->h)
                    {
                        iniciar_operacao(&app, botoes[i].operacao);
                    }
                }
            }
        }

        agora = SDL_GetTicks();
        dt = (float)(agora - ultimo) / 1000.0f;
        ultimo = agora;

        /* avanca a animacao usando o tempo que passou desde o ultimo quadro */
        if(app.animacao.ativa)
        {
            app.animacao.progresso += dt / DURACAO_ANIMACAO;
            if(app.animacao.progresso >= 1.0f)
            {
                finalizar_operacao(&app);
            }
        }
        if(app.tempo_erro > 0.0f)
        {
            app.tempo_erro -= dt;
        }

        desenhar_cena(&app, renderizador, botoes, 4);
        if(app.pedir_captura)
        {
            salvar_captura(&app, renderizador);
            app.pedir_captura = 0;
        }
        SDL_RenderPresent(renderizador);
        SDL_Delay(5);
    }

    destruir_deque(app.deque);
    SDL_DestroyRenderer(renderizador);
    SDL_DestroyWindow(janela);
    SDL_Quit();
    return 0;
}
