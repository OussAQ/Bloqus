#include "arena_manager.h"

ArenaManager::ArenaManager(QWidget *parent) : QMainWindow(parent) {
    _arenaWidget = new ArenaWidget(this);
    setCentralWidget(_arenaWidget);
}