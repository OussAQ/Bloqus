#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>
#include <math.h>
#include <stdarg.h>

#define MAX_PIECE_SIZE 5
#define MAX_PIECES 21
#define GRID_SIZE 20
#define BUFFER_SIZE 1024

// Piece orientations
#define PIECE_FLIP_NONE 0
#define PIECE_FLIP_HORIZONTAL 1
#define PIECE_FLIP_VERTICAL 2
#define PIECE_FLIP_BOTH 3

// Game board representation
typedef struct {
    int cells[GRID_SIZE][GRID_SIZE];
    int width;
    int height;
} Board;

// Represents a game piece
typedef struct {
    int id;             // The piece ID (shape)
    int rows;           // Number of rows in the piece
    int cols;           // Number of columns in the piece
    int cells[MAX_PIECE_SIZE][MAX_PIECE_SIZE]; // The piece cells (1 = filled, 0 = empty)
    int value;          // The piece value (typically number of cells)
    bool available;     // Is the piece still available
} Piece;

// Represents a possible move
typedef struct {
    int piece_id;       // Which piece to play
    int row;            // Destination row
    int col;            // Destination column
    int rotations;      // Number of 90° clockwise rotations
    int flips;          // Flip orientation (NONE, HORIZONTAL, VERTICAL, BOTH)
    double score;       // Move evaluation score
} Move;

// Game state
typedef struct {
    Board board;
    int num_players;
    int player_id;
    Piece pieces[MAX_PIECES];
    int num_pieces;
    int move_count;  // How many moves this player has made
} GameState;

GameState game;

// Function prototypes
void initialize_game();
void read_initial_game_data();
void read_piece_data(Piece *piece);
void print_board();
void print_piece(Piece *piece);
void generate_moves(Move *moves, int *num_moves);
bool is_valid_move(Piece *piece, int row, int col, int rotations, int flips);
void evaluate_moves(Move *moves, int num_moves);
void sort_moves(Move *moves, int num_moves);
void rotate_piece(Piece *original, Piece *rotated, int rotations);
void flip_piece(Piece *original, Piece *flipped, int flip_type);
int count_piece_cells(Piece *piece);
bool can_place_piece(Piece *piece, int row, int col);
bool has_corner_connection(Piece *piece, int row, int col);
bool has_side_connection(Piece *piece, int row, int col);
int get_starting_corner(int player_id);
double score_move(Piece *piece, int row, int col);

// Helper functions
void debug_log(const char *format, ...);

int main() {
    // Seed the random number generator
    srand(time(NULL));
    
    // Initialize game
    initialize_game();
    
    // Read initial game data
    read_initial_game_data();
    
    char buffer[BUFFER_SIZE];
    
    // Main game loop
    while (1) {
        // Wait for move request
        if (fgets(buffer, BUFFER_SIZE, stdin) == NULL) {
            break;
        }
        
        buffer[strcspn(buffer, "\n")] = 0;  // Remove newline
        
        if (strcmp(buffer, "MOVE_REQUEST") == 0) {
            Move moves[1000];  // Large enough to hold all possible moves
            int num_moves = 0;
            
            // Generate all possible valid moves
            generate_moves(moves, &num_moves);
            
            if (num_moves > 0) {
                // Evaluate and sort moves
                evaluate_moves(moves, num_moves);
                sort_moves(moves, num_moves);
                
                // Select the best move
                Move best_move = moves[0];
                
                // Send move response
                printf("%d %d %d %d %d\n", best_move.piece_id, best_move.row, best_move.col, 
                       best_move.rotations, best_move.flips);
                fflush(stdout);
                
                // Mark the piece as used
                for (int i = 0; i < game.num_pieces; i++) {
                    if (game.pieces[i].id == best_move.piece_id) {
                        game.pieces[i].available = false;
                        break;
                    }
                }
                
                game.move_count++;
            } else {
                // No valid moves, pass
                printf("0 0 0 0 0\n");
                fflush(stdout);
            }
        }
    }
    
    return 0;
}

void initialize_game() {
    memset(&game, 0, sizeof(GameState));
    
    // Initialize board
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            game.board.cells[i][j] = 0;
        }
    }
    
    game.board.width = GRID_SIZE;
    game.board.height = GRID_SIZE;
    game.move_count = 0;
}

void read_initial_game_data() {
    char buffer[BUFFER_SIZE];
    
    // Read number of players and player ID
    fgets(buffer, BUFFER_SIZE, stdin);
    sscanf(buffer, "%d %d", &game.num_players, &game.player_id);
    
    // Read board dimensions
    fgets(buffer, BUFFER_SIZE, stdin);
    sscanf(buffer, "%d %d", &game.board.height, &game.board.width);
    
    // Read initial board state (20x20 board)
    for (int i = 0; i < game.board.height; i++) {
        fgets(buffer, BUFFER_SIZE, stdin);
        for (int j = 0; j < game.board.width && j < (int)strlen(buffer); j++) {
            char cell = buffer[j];
            if (cell >= '1' && cell <= '4') {
                // Corner cells are markers, not player pieces yet
                game.board.cells[i][j] = 0;
            } else if (cell == '#') {
                game.board.cells[i][j] = -1;  // Border or invalid cell
            } else {
                game.board.cells[i][j] = 0;  // Empty cell
            }
        }
    }
    
    // Read number of available pieces
    fgets(buffer, BUFFER_SIZE, stdin);
    sscanf(buffer, "%d", &game.num_pieces);
    
    // Read each piece
    for (int i = 0; i < game.num_pieces; i++) {
        read_piece_data(&game.pieces[i]);
        game.pieces[i].available = true;
        game.pieces[i].value = count_piece_cells(&game.pieces[i]);
    }
    
    debug_log("Initialized player %d with %d pieces\n", game.player_id, game.num_pieces);
}

void read_piece_data(Piece *piece) {
    char buffer[BUFFER_SIZE];
    
    // Read piece header (id, rows, cols)
    fgets(buffer, BUFFER_SIZE, stdin);
    sscanf(buffer, "%d %d %d", &piece->id, &piece->rows, &piece->cols);
    
    // Initialize piece cells
    for (int i = 0; i < MAX_PIECE_SIZE; i++) {
        for (int j = 0; j < MAX_PIECE_SIZE; j++) {
            piece->cells[i][j] = 0;
        }
    }
    
    // Read piece shape
    for (int i = 0; i < piece->rows; i++) {
        fgets(buffer, BUFFER_SIZE, stdin);
        for (int j = 0; j < piece->cols && j < (int)strlen(buffer); j++) {
            if (buffer[j] == 'X') {
                piece->cells[i][j] = 1;
            } else {
                piece->cells[i][j] = 0;
            }
        }
    }
}

void print_board() {
    for (int i = 0; i < game.board.height; i++) {
        for (int j = 0; j < game.board.width; j++) {
            if (game.board.cells[i][j] == 0)
                fprintf(stderr, ".");
            else if (game.board.cells[i][j] == -1)
                fprintf(stderr, "#");
            else
                fprintf(stderr, "%d", game.board.cells[i][j]);
        }
        fprintf(stderr, "\n");
    }
}

void print_piece(Piece *piece) {
    fprintf(stderr, "Piece ID: %d (%dx%d)\n", piece->id, piece->rows, piece->cols);
    for (int i = 0; i < piece->rows; i++) {
        for (int j = 0; j < piece->cols; j++) {
            fprintf(stderr, "%c", piece->cells[i][j] ? 'X' : '.');
        }
        fprintf(stderr, "\n");
    }
}

int count_piece_cells(Piece *piece) {
    int count = 0;
    for (int i = 0; i < piece->rows; i++) {
        for (int j = 0; j < piece->cols; j++) {
            if (piece->cells[i][j] == 1) {
                count++;
            }
        }
    }
    return count;
}

void rotate_piece(Piece *original, Piece *rotated, int rotations) {
    // Normalize rotations to 0-3
    rotations = rotations % 4;
    
    // Copy the original piece to start
    memcpy(rotated, original, sizeof(Piece));
    
    if (rotations == 0) {
        return;  // No rotation needed
    }
    
    // Perform the rotation
    for (int r = 0; r < rotations; r++) {
        // Create a temporary piece for this rotation
        Piece temp;
        memcpy(&temp, rotated, sizeof(Piece));
        
        // Swap rows and columns
        int new_rows = temp.cols;
        int new_cols = temp.rows;
        
        // Clear rotated piece
        for (int i = 0; i < MAX_PIECE_SIZE; i++) {
            for (int j = 0; j < MAX_PIECE_SIZE; j++) {
                rotated->cells[i][j] = 0;
            }
        }
        
        // Rotate 90 degrees clockwise
        for (int i = 0; i < temp.rows; i++) {
            for (int j = 0; j < temp.cols; j++) {
                rotated->cells[j][temp.rows-1-i] = temp.cells[i][j];
            }
        }
        
        rotated->rows = new_rows;
        rotated->cols = new_cols;
    }
}

void flip_piece(Piece *original, Piece *flipped, int flip_type) {
    // Copy the original piece to start
    memcpy(flipped, original, sizeof(Piece));
    
    if (flip_type == PIECE_FLIP_NONE) {
        return;  // No flip needed
    }
    
    // Horizontal flip
    if (flip_type == PIECE_FLIP_HORIZONTAL || flip_type == PIECE_FLIP_BOTH) {
        Piece temp;
        memcpy(&temp, flipped, sizeof(Piece));
        
        for (int i = 0; i < temp.rows; i++) {
            for (int j = 0; j < temp.cols; j++) {
                flipped->cells[i][temp.cols-1-j] = temp.cells[i][j];
            }
        }
    }
    
    // Vertical flip
    if (flip_type == PIECE_FLIP_VERTICAL || flip_type == PIECE_FLIP_BOTH) {
        Piece temp;
        memcpy(&temp, flipped, sizeof(Piece));
        
        for (int i = 0; i < temp.rows; i++) {
            for (int j = 0; j < temp.cols; j++) {
                flipped->cells[temp.rows-1-i][j] = temp.cells[i][j];
            }
        }
    }
}

bool can_place_piece(Piece *piece, int row, int col) {
    // Check if the entire piece fits on the board
    if (row < 0 || col < 0 || row + piece->rows > game.board.height || col + piece->cols > game.board.width) {
        return false;
    }
    
    // Check if the piece overlaps with any existing pieces
    for (int i = 0; i < piece->rows; i++) {
        for (int j = 0; j < piece->cols; j++) {
            if (piece->cells[i][j] == 1) {
                int board_row = row + i;
                int board_col = col + j;
                
                if (board_row < 0 || board_row >= game.board.height || 
                    board_col < 0 || board_col >= game.board.width || 
                    game.board.cells[board_row][board_col] != 0) {
                    return false;
                }
            }
        }
    }
    
    return true;
}

int get_starting_corner(int player_id) {
    // Return the corner corresponding to player ID
    switch (player_id) {
        case 0: return 0;               // Top-left (0,0)
        case 1: return game.board.width-1; // Top-right (0,width-1)
        case 2: return game.board.width-1 + game.board.height-1 * game.board.width; // Bottom-right (height-1,width-1)
        case 3: return (game.board.height-1) * game.board.width; // Bottom-left (height-1,0)
        default: return 0;
    }
}

bool has_corner_connection(Piece *piece, int row, int col) {
    // For the first move, check if the piece covers the player's starting corner
    if (game.move_count == 0) {
        int corner_row, corner_col;
        
        // Determine starting corner based on player ID
        switch (game.player_id) {
            case 0: // Top-left
                corner_row = 0;
                corner_col = 0;
                break;
            case 1: // Top-right
                corner_row = 0;
                corner_col = game.board.width - 1;
                break;
            case 2: // Bottom-right
                corner_row = game.board.height - 1;
                corner_col = game.board.width - 1;
                break;
            case 3: // Bottom-left
                corner_row = game.board.height - 1;
                corner_col = 0;
                break;
            default:
                return false;
        }
        
        // Check if the piece covers the starting corner
        if (corner_row >= row && corner_row < row + piece->rows &&
            corner_col >= col && corner_col < col + piece->cols) {
            return piece->cells[corner_row - row][corner_col - col] == 1;
        }
        return false;
    }
    
    // For subsequent moves, check for diagonal (corner) connections
    for (int i = 0; i < piece->rows; i++) {
        for (int j = 0; j < piece->cols; j++) {
            if (piece->cells[i][j] == 1) {
                int board_row = row + i;
                int board_col = col + j;
                
                // Check the four diagonal neighbors
                int dr[] = {-1, -1, 1, 1};
                int dc[] = {-1, 1, -1, 1};
                
                for (int k = 0; k < 4; k++) {
                    int nr = board_row + dr[k];
                    int nc = board_col + dc[k];
                    
                    if (nr >= 0 && nr < game.board.height && nc >= 0 && nc < game.board.width &&
                        game.board.cells[nr][nc] == game.player_id + 1) {
                        return true;
                    }
                }
            }
        }
    }
    
    return false;
}

bool has_side_connection(Piece *piece, int row, int col) {
    // Check if the piece has any side connection with an existing piece of the same player
    for (int i = 0; i < piece->rows; i++) {
        for (int j = 0; j < piece->cols; j++) {
            if (piece->cells[i][j] == 1) {
                int board_row = row + i;
                int board_col = col + j;
                
                // Check the four adjacent neighbors
                int dr[] = {-1, 0, 1, 0};
                int dc[] = {0, 1, 0, -1};
                
                for (int k = 0; k < 4; k++) {
                    int nr = board_row + dr[k];
                    int nc = board_col + dc[k];
                    
                    if (nr >= 0 && nr < game.board.height && nc >= 0 && nc < game.board.width &&
                        game.board.cells[nr][nc] == game.player_id + 1) {
                        return true;
                    }
                }
            }
        }
    }
    
    return false;
}

bool is_valid_move(Piece *piece, int row, int col, int rotations, int flips) {
    // Generate the actual piece with rotations and flips applied
    Piece transformed_piece;
    
    // First apply flips
    flip_piece(piece, &transformed_piece, flips);
    
    // Then apply rotations
    Piece rotated_piece;
    rotate_piece(&transformed_piece, &rotated_piece, rotations);
    
    // Check if the piece can be placed on the board
    if (!can_place_piece(&rotated_piece, row, col)) {
        return false;
    }
    
    // For the first move, check if the piece covers the player's starting corner
    if (game.move_count == 0) {
        return has_corner_connection(&rotated_piece, row, col);
    }
    
    // For subsequent moves, check for corner connections but no side connections
    if (!has_corner_connection(&rotated_piece, row, col)) {
        return false;
    }
    
    if (has_side_connection(&rotated_piece, row, col)) {
        return false;
    }
    
    return true;
}

double score_move(Piece *piece, int row, int col) {
    // Basic strategy: Prioritize moves that maximize piece value and create opportunities
    double score = piece->value; // Start with the piece value
    
    // Prefer pieces that extend into the center of the board
    double center_row = game.board.height / 2.0;
    double center_col = game.board.width / 2.0;
    
    // Calculate distance to center for each cell of the piece and average it
    double total_dist = 0;
    int cell_count = 0;
    
    for (int i = 0; i < piece->rows; i++) {
        for (int j = 0; j < piece->cols; j++) {
            if (piece->cells[i][j] == 1) {
                double d_row = center_row - (row + i);
                double d_col = center_col - (col + j);
                total_dist += sqrt(d_row * d_row + d_col * d_col);
                cell_count++;
            }
        }
    }
    
    // Closer to center is better (negative influence)
    double avg_dist = cell_count > 0 ? total_dist / cell_count : 0;
    score -= avg_dist * 0.5;
    
    // Bonus for creating many corner connections
    int corner_connections = 0;
    
    for (int i = 0; i < piece->rows; i++) {
        for (int j = 0; j < piece->cols; j++) {
            if (piece->cells[i][j] == 1) {
                int board_row = row + i;
                int board_col = col + j;
                
                // Check the four diagonal neighbors for potential connections
                int dr[] = {-1, -1, 1, 1};
                int dc[] = {-1, 1, -1, 1};
                
                for (int k = 0; k < 4; k++) {
                    int nr = board_row + dr[k];
                    int nc = board_col + dc[k];
                    
                    if (nr >= 0 && nr < game.board.height && nc >= 0 && nc < game.board.width &&
                        game.board.cells[nr][nc] == 0) { // Empty cell
                        corner_connections++;
                    }
                }
            }
        }
    }
    
    score += corner_connections * 0.5;
    
    // Slightly randomize score to avoid always choosing the same move pattern
    score += (rand() % 100) * 0.01;
    
    return score;
}

void generate_moves(Move *moves, int *num_moves) {
    *num_moves = 0;
    
    // Try all available pieces
    for (int p = 0; p < game.num_pieces; p++) {
        if (!game.pieces[p].available) {
            continue;
        }
        
        Piece *piece = &game.pieces[p];
        
        // Try all orientations (flips and rotations)
        for (int flip = 0; flip < 4; flip++) {
            for (int rotation = 0; rotation < 4; rotation++) {
                Piece transformed_piece;
                
                // Apply flip
                flip_piece(piece, &transformed_piece, flip);
                
                // Apply rotation
                Piece rotated_piece;
                rotate_piece(&transformed_piece, &rotated_piece, rotation);
                
                // Try all possible positions on the board
                for (int row = 0; row < game.board.height; row++) {
                    for (int col = 0; col < game.board.width; col++) {
                        if (is_valid_move(&rotated_piece, row, col, rotation, flip)) {
                            // Add this move to the list
                            moves[*num_moves].piece_id = piece->id;
                            moves[*num_moves].row = row;
                            moves[*num_moves].col = col;
                            moves[*num_moves].rotations = rotation;
                            moves[*num_moves].flips = flip;
                            (*num_moves)++;
                        }
                    }
                }
            }
        }
    }
    
    debug_log("Generated %d valid moves\n", *num_moves);
}

void evaluate_moves(Move *moves, int num_moves) {
    for (int i = 0; i < num_moves; i++) {
        Piece *piece = NULL;
        
        // Find the piece
        for (int p = 0; p < game.num_pieces; p++) {
            if (game.pieces[p].id == moves[i].piece_id) {
                piece = &game.pieces[p];
                break;
            }
        }
        
        if (piece == NULL) {
            moves[i].score = -1000; // Invalid move
            continue;
        }
        
        // Apply transformations to get the actual piece shape
        Piece transformed_piece;
        flip_piece(piece, &transformed_piece, moves[i].flips);
        
        Piece rotated_piece;
        rotate_piece(&transformed_piece, &rotated_piece, moves[i].rotations);
        
        // Score the move
        moves[i].score = score_move(&rotated_piece, moves[i].row, moves[i].col);
    }
}

int compare_moves(const void *a, const void *b) {
    Move *move_a = (Move *)a;
    Move *move_b = (Move *)b;
    
    if (move_a->score > move_b->score) return -1;
    if (move_a->score < move_b->score) return 1;
    return 0;
}

void sort_moves(Move *moves, int num_moves) {
    qsort(moves, num_moves, sizeof(Move), compare_moves);
}

void debug_log(const char *format, ...) {
    va_list args;
    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);
    fflush(stderr);
} 