#ifndef ARENAMANAGER_H
#define ARENAMANAGER_H

#include <QMainWindow>
#include "arena_widget.h"

class ArenaManager : public QMainWindow {
    Q_OBJECT

public:
    explicit ArenaManager(QWidget *parent = nullptr);

private:
    ArenaWidget *_arenaWidget;
};

#endif // ARENAMANAGER_H
