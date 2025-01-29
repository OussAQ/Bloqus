#ifndef ARENA_MANAGER_H 
#define ARENA_MANAGER_H

#include <QMainWindow>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QListWidget>
#include <QTextEdit>
#include <QLabel>
#include <QFileDialog> 
#include "bloqus_widget.h"

class ArenaManager : public QMainWindow {
    Q_OBJECT  

public:
    explicit ArenaManager(QWidget *parent = nullptr);

private slots:
    void onAddPlayerButtonClicked();  

private:
    BloqusWidget *_bloqus_widget;
    QListWidget *playerList;
};

#endif // ARENA_MANAGER_H
