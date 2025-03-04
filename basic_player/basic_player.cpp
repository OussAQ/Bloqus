#include <random>
#include <algorithm>
#include <cmath>

struct Position {
    int row;
    int col;
};

struct Move {
    int pieceId;
    Position pos;
    double value;
    bool isValid;
};

class ExternalPlayer {
public:
    ExternalPlayer() : m_playerId(1) {
        for (int i = 1; i <= 21; i++) {
            m_availablePieces.push_back(i);
        }
    }

    void processInput() {
        QTextStream in(stdin);
        QTextStream out(stdout);

        while (!in.atEnd()) {
            QString line = in.readLine();
            
            if (line.contains("MOVE_REQUEST")) {
                Move move = findMove();
                if (move.isValid) {
                    out << QString("%1 %2 %3\n")
                           .arg(m_playerId)
                           .arg(move.pos.row)
                           .arg(move.pos.col);
                    out.flush();
                }
            }
        }
    }

private:
    int m_playerId;
    QVector<int> m_availablePieces;

    double evaluateMove(const Move& move) const {
        return move.pieceId;
    }

    QVector<Move> generatePossibleMoves() {
        QVector<Move> moves;
        
        for (int piece : m_availablePieces) {
            for (int row = 0; row < 20; row++) {
                for (int col = 0; col < 20; col++) {
                    if (isValidMove(piece, row, col)) {
                        moves.push_back({piece, {row, col}, 0.0, true});
                    }
                }
            }
        }

        return moves;
    }

    bool isValidMove(int piece, int row, int col) {
        return (row >= 0 && row < 20 && col >= 0 && col < 20);
    }

    Move findMove() {
        QVector<Move> moves = generatePossibleMoves();
        if (moves.empty()) {
            return Move{0, {-1, -1}, 0.0, false};
        }

        for (Move& move : moves) {
            move.value = evaluateMove(move);
        }

        std::sort(moves.begin(), moves.end(), 
                 [](const Move& a, const Move& b) { return a.value > b.value; });

        auto moveIter = moves.begin() + 1;
        while (moveIter != moves.end() && 
               std::fabs(moveIter->value - moves.front().value) < 0.25) {
            ++moveIter;
        }

        std::random_device rd;
        std::mt19937 gen(rd());
        std::shuffle(moves.begin(), moveIter, gen);

        return moves.front();
    }
};

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);
    
    ExternalPlayer player;
    player.processInput();
    
    return app.exec();
}