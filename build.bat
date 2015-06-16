@echo off
echo Compilando Auto Clicker...
g++ main.cpp -o AutoClicker.exe -mwindows -static-libgcc -static-libstdc++
if %errorlevel% neq 0 (
    echo [ERRO] Falha na compilacao!
    exit /b %errorlevel%
)
echo [SUCESSO] Compilacao finalizada com sucesso!
echo Execute AutoClicker.exe para usar.
