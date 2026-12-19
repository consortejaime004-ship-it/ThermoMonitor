@echo off
cd /d "%~dp0"
gcc -std=c11 -Wall -Wextra -Wpedantic testes.c sensores.c fila.c pilha.c estatisticas.c algoritmos.c ficheiros.c -o testes.exe -lm
if errorlevel 1 (echo Falha na compilacao.& pause & exit /b 1)
testes.exe
if errorlevel 1 (echo Testes falharam.& pause & exit /b 1)
pause
