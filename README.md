# Rythm Yeen

A small rhythm game. The menu is the first screen. Ctrl+0 opens the rhythm test, and Z is the button you press on the beat.

## Where to change things

- `src/main.c` opens the window, plays the music, and switches scenes.
- `src/menu.c` draws the title screen and the Quit button.
- `src/test.c` is one rhythm game. The list at the top is the beats that expect a Z press. Beat 0 is the first beat. The three beats before each number light the warning circles.
- `src/rhythm.c` checks whether Z landed on time. A new rhythm game should call this file instead of copying `test.c`.
- `resources/` holds the music and pictures.

To add a press, put another number in `pressBeats` in `src/test.c`.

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

## License

This project started from Raylib-Quickstart by Jeffery Myers, which is marked CC0 1.0. `src/resource_dir.h` is MIT, copyright 2022 Jeffery Myers.
