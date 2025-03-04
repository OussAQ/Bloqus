#include "arena_manager.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    ArenaManager window;
    window.setWindowTitle("Bloqus Arena");
    window.resize(800, 600);
    window.show();
    return app.exec();
}
