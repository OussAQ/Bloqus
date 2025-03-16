# bloqus-arena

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

### Tournament Manager (for teachers)

```
$ make tournament
$ ./build/bloqusTournament
```

### Cleaning

Clean previous builds with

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

## Authors

### Original Bloqus game (Qt/C++ 4.5.1)

- Yves Bailly (hosted by TuxFamily: <https://bloqus.tuxfamily.org/>)

### Qt6 Bloqus port, Bloqus Arena & Tournament Manager

- Oussama Aqebli <oussama.aqebli@ecole.ensicaen.fr>
- Imane El-Ouatili <imane.el-ouatili@ecole.ensicaen.fr>
- Rania Fouad <rania.fouad@ecole.ensicaen.fr>
- Morgan Gillette <morgan.gillette@ecole.ensicaen.fr>
- Daphné Larrivain <daphne.larrivain@ecole.ensicaen.fr>
