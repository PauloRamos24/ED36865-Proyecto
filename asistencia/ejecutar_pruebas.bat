@echo off
REM Compila y ejecuta las pruebas unitarias (requiere g++ de MinGW en el PATH)
if not exist build mkdir build
g++ -std=c++11 -Wall -Wextra -g src\model\*.cpp src\util\Validador.cpp src\util\Consola.cpp src\controller\Persistencia.cpp tests\*.cpp -o build\pruebas.exe
if errorlevel 1 exit /b 1
cd build
pruebas.exe %1
cd ..
