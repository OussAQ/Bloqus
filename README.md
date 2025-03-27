# Bloqus Arena

[[_TOC_]]

## Description

This repository combines two programs based on the **Bloqus** video game originally developed by Yves Bailly (see [authors](#authors)), and being itself based on the **Blokus** board game. 

**Bloqus Arena** is a server displaying Bloqus games controlled by external player programs.

**Tournament Manager** allows the organization of a tournament in a set format.

## How to use?

### Bloqus Arena (for students)

```
$ make arena
$ ./build/bloqusArena
```

### Bloqus Tournament (tournament manager for teachers)

```
$ make tournament
$ ./build/bloqusTournament
```

### Cleaning

Clean build files with

```
$ make clean
```

Or deep clean with

```
$ make distclean
```

## Testing

Build and run unit tests with

```
$ make test_bloqus
$ ./build/test_bloqus
```

## Dependencies

### Make and CMake

If not already installed, you will need `make` and `cmake`

```
$ apt install build-essential cmake
```

### Qt6

The Qt6 Installer will require:

```
$ apt install libxcb-cursor0 libxcb-cursor-dev
```

Get Qt6 from: https://www.qt.io/download-qt-installer-oss

Finally, install the Qt6 packages:

```
$ apt install qt6-base-dev qt6-tools-dev qt6-tools-dev-tools libglx-dev
libgl1-mesa-dev qt6-l10n-tools
```

## TODO

This section contains a list of upgrades one would want to implement into this project.

### Player program

- Develop one or multiple player programs that follow various algorithm (naive, minimax, AI, etc.)

### Bloqus

- Beautify/modernize the game board
- Choose the position of each player on the board (for now, it depends on the order in which they are added to the game)
- Allow the user to choose a 1vs1 configuration where the player programs and duplicated (2x the same program against 2x the other)

### Bloqus Arena

- Refactor the code (including splitting into several classes)

### Bloqus Tournament

- Display real time state of the tournament tree
- Display an overview of the pools (not only the current one being played)
- Allow custom tournament formats (for now, the format of the tournament is hard coded with a set number of players, pools, etc.)

## Authors

### Original Bloqus game (Qt/C++ 4.5.1)

- Yves Bailly (hosted by TuxFamily: <https://bloqus.tuxfamily.org/>)

### Qt6 Bloqus port, Bloqus Arena & Tournament Manager

- Oussama Aqebli <oussama.aqebli@ecole.ensicaen.fr>
- Imane El-Ouatili <imane.el-ouatili@ecole.ensicaen.fr>
- Rania Fouad <rania.fouad@ecole.ensicaen.fr>
- Morgan Gillette <morgan.gillette@ecole.ensicaen.fr>
- Daphné Larrivain <daphne.larrivain@ecole.ensicaen.fr>
