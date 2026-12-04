# Trabalho 2 - Deque Circular

Trabalho desenvolvido para a disciplina de Laboratório de Programação 2.

## Sobre o projeto

O projeto implementa um Deque Circular em C, usando ponteiros, e simula as operações com animações usando a biblioteca SDL3.

Operações:

- Inserir no início
- Inserir no fim
- Remover do início
- Remover do fim

![Tela do programa](docs/prints/interface_completa.png)

## Estrutura do projeto

- `TADs/` — arquivos da biblioteca do deque (`deque.h` e `deque.c`)
- `main/` — programa principal, animação e desenho com SDL3
- `docs/` — relatório em PDF e prints das execuções
- `.vscode/` — configuração do VS Code (MinGW + SDL3)
- `build.bat` — compila o projeto pela linha de comando

## Como executar

1. Baixe o MinGW (winlibs) e o `SDL3-devel-3.2.20-VC.zip`, como nos tutoriais da disciplina;
2. Copie o `SDL3.dll` (pasta `lib\x64` do SDL3) para a pasta do projeto, ao lado do `main/` e do `TADs/`;
3. Ajuste os caminhos do `gcc.exe` e do SDL3 no `.vscode/tasks.json` (ou a variável `SDL3_DIR` no `build.bat`);
4. Compile com `Ctrl+Shift+B` no VS Code, ou execute o `build.bat`. Pelo terminal:

```
gcc -g main/main.c main/animacao.c main/desenho.c TADs/deque.c -o deque_circular.exe -ITADs -I"C:/SDL_libs/SDL3-3.2.20/include" -L"C:/SDL_libs/SDL3-3.2.20/lib/x64" -lSDL3 -lm
```

5. Execute o `deque_circular.exe`.

## Controles

| Tecla | Ação |
|-------|------|
| `Q` / `W` | inserir no início / no fim |
| `A` / `S` | remover do início / do fim |
| `0` a `9` | digitar o valor a inserir (vazio = valor aleatório) |
| `C` | limpar o deque |
| `P` | salvar captura de tela |
| `Esc` | sair |

Os quatro botões da tela também funcionam com o mouse.

## Linguagem

- C
- SDL3
- VS Code com MinGW

## Autor

Fernando
