#ifndef LEVELBUILDER_H
#define LEVELBUILDER_H

#include <vector>

#include "Level.h"

class LevelBuilder {
   private:
    std::vector<Pool*> initPools(std::vector<Player*> players);
    std::vector<Pool*> initPoolsDouble(std::vector<Player*> players);

    Level* buildLevel0(std::vector<Player*> players);
    Level* buildLevel1(std::vector<Player*> players);
    Level* buildLevel2(std::vector<Player*> players);
    Level* buildLevel3(std::vector<Player*> players);

   public:
    LevelBuilder();

    Level* buildLevel(int levelNumber, std::vector<Player*> players);
};

#endif  // LEVELBUILDER_H
