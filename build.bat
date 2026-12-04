@echo off
rem Compila o projeto com MinGW (gcc) e SDL3, como no tutorial do professor.
rem 1) Deixe o gcc.exe no PATH (ou escreva o caminho completo no lugar de "gcc").
rem 2) Ajuste SDL3_DIR para a pasta extraida de SDL3-devel-3.2.20-VC.zip
rem    (a pasta que contem "include" e "lib").
set SDL3_DIR=C:\SDL_libs\SDL3-3.2.20

gcc -g main\main.c main\animacao.c main\desenho.c TADs\deque.c -o deque_circular.exe ^
    -ITADs -I"%SDL3_DIR%\include" -L"%SDL3_DIR%\lib\x64" ^
    -lSDL3 -lm
if errorlevel 1 (
    echo Erro de compilacao.
    exit /b 1
)

copy /Y "%SDL3_DIR%\lib\x64\SDL3.dll" . >nul
echo OK: deque_circular.exe gerado (SDL3.dll copiada para esta pasta).
