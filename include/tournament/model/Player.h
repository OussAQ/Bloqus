#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include <vector>

class Player {
   private:
    std::string _name;
    std::string _filePath;
    bool _hasBeenFirst;
    std::vector<unsigned int> _pendingScores;
    unsigned int _globalScore;

   public:
    Player(const std::string& name, const std::string& filePath);
    std::string getName() const;
    std::string getFilePath();

    unsigned int globalScore() const;
    void globalScore(unsigned int score);

    bool hasBeenFirst();
    void hasBeenFirst(bool hasBeenFirst);

    friend std::ostream& operator<<(std::ostream& os, const Player& obj);

    void pendingScore(unsigned int score);
    /**
     * @brief wipes the pending scores and adds them to the global score.
     */
    void processPendingScores();
    unsigned int sumPendingScores() const;
};

#endif  // PLAYER_H
