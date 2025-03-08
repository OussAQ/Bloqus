# Bloqus Players

This file describes some elements that one may find useful to develop a player program.

## Player - Manager communication

- The manager sends data to the player's `stdin`.

```c
char received[BUFFER_SIZE];
while (1) {
    fgets(received, BUFFER_SIZE, stdin);
    // ...
}
```

- The player sends its action to play to the manager through `stdout`

```c
char to_send[BUFFER_SIZE];
sprintf(to_send, "%d %d %d", piece_id, x, y);
fprintf(stdout, "%s", to_send);
fflush(stdout); 
```

- The player can write debug informations on `stderr`, and the manager will display it

```c
fprintf(stderr, "    Action: %s   Gas remaining: %d\n", action, gasLevel);
fflush(stderr);
```

## Game flow

1. The manager starts the player program.

2. The manager sends initial informations on the game to the player:

- The total number of players (between 1 and 4), and the player id (between 1 and 4).

``` 
4 3
```

- The map dimensions (rows and columns).

```
20 20
```

- The map shape with each player's position. For example,

```
1##################2
####################
####################
####################
####################
####################
####################
####################
####################
####################
####################
####################
####################
####################
####################
####################
####################
####################
####################
4##################3
```

- The number of pieces

```
21
```

- Every piece id, dimensions and shapes

```
1 1 1
@
2 1 2 
@@
3 3 1 
@
@
@
4 2 2
@@
 @
...etc...
```

- The inital number of rotations (clockwise, between 0 and 3) and flips (0: no flip, 1: horizontal flip, 2: vertical flip, 3: both)

3. While the game is not finished, the manager sends to the player, every time it is its turn, what the other players played (the player has to reconstruct the state of the game). For example, if the player's id is 3:


```
1: 12 4 5 0 1; 2: 3 2 11 2 0; 4: 17 15 3 0 0-
```

Where:

```
1:          12         4 5                                0                     1;
^~~~~~~~~~~ ^~~~~~~~~~ ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ ^~~~~~~~~~~~~~~~~~~~~ ^~~~~~~
| player id | piece id | (x, y) coordinates of the action | number of rotations | flips
```

4. The player writes its action to play on `stdout`. For example,

```
12 14 7 3 0
```

