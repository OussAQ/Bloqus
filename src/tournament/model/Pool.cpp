#include "Pool.h"

#include <iostream>

using namespace std;

Pool::Pool(vector<Player*> players) : _players(players) {}

Player* Pool::player(int index) { return _players.at(index); }

vector<Player*> Pool::players() { return _players; }

int Pool::size() const { return _players.size(); }

ostream& operator<<(ostream& os, const Pool& obj) {
    os << obj.size() << endl;
    for (auto& p : obj._players) {
        os << p->getName() << "\n";
    }
    return os;
}
