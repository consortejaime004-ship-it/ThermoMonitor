@echo off
cd /d "%~dp0"
gcc -std=c11 -Wall -Wextra -Wpedantic main.c sensores.c fila.c pilha.c estatisticas.c algoritmos.c ficheiros.c -o monitor.exe -lm
if errorlevel 1 (echo Falha na compilacao.& pause & exit /b 1)
echo Compilacao concluida. Execute monitor.exe.
pause
