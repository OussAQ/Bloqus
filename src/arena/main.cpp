#include <QApplication>
#include <QMainWindow>
#include "arena_manager.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    QMainWindow mainWindow;
    mainWindow.setWindowTitle("Bloqus Arena Manager");
    
    ArenaManager *arenaManager = new ArenaManager(&mainWindow);
    mainWindow.setCentralWidget(arenaManager);
    
    mainWindow.resize(1024, 768);
    mainWindow.show();
    
    return app.exec();
}
