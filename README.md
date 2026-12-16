# Rythm Yeen

Ajude as hienas a se preparar para a luta contra os cachorrinhos com o poder da musica!

## O que é cada coisa

- `src/main.c` O main, junta tudo.
- `src/menu.c` O menu e os três tutoriais.
- `src/test.c` lugar de teste, aperte ctrl+0 para abrir (ctrl+1 para voltar ao menu).
- `src/rhythm.c` Onde todos os calculos de ritmo acontecem.
- `resources/` Todas as musica e imagens.
- `gameCoffee.c, gameWork.c, gameSpy.c` Os minigames.

## Controles

**Z**

É isso, aperte um dos três minigames e o tutorial explica como se joga

## Autores

Esse jogo foi feito por Matheus P. e Miguel A.

## Linux

The build downloads raylib and compiles it. A raylib package already installed on the system is not used.

On Debian or Ubuntu:

```
sudo apt install build-essential libgl1-mesa-dev libx11-dev libxrandr-dev libxi-dev libxinerama-dev libxcursor-dev libxext-dev
```

From the project root, the first time:

```
cd build
chmod +x premake5
./premake5 gmake
cd ..
make
./bin/Debug/Rythm-Yeen
```

`./bin/Debug/Rythm-Yeen` is the last program `make` built. After you change the code, run `make` again before that command, or the old program keeps running. Run `./premake5` from the `build` folder. The first run needs internet to download raylib.

## Windows

Install MinGW-W64, double-click `build-MinGW-W64.bat`, then run `mingw32-make` from the project root. The game is `bin/Debug/Rythm-Yeen.exe`.

## Mac

From the project root:

```
cd build
./premake5.osx gmake
cd ..
make
```
