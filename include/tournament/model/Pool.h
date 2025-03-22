#ifndef POOL_H
#define POOL_H

#include <vector>

#include "Player.h"

class Pool {
   private:
    std::vector<Player*> _players;

   public:
    Pool(std::vector<Player*> players);
    friend std::ostream& operator<<(std::ostream& os, const Pool& obj);
    Player* player(int index);
    std::vector<Player*> players();
    int size() const;
};

#endif  // POOL_H
