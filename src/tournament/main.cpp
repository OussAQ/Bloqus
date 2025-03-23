#include "TournamentMainWidget.h"

#include <QApplication>
#include <QMainWindow>
#include <QScreen>

#include "TournamentMainWidget.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    QMainWindow mainWindow;
    mainWindow.setWindowTitle("Bloqus Tournament");

    TournamentMainWidget* centralWidget = new TournamentMainWidget(&mainWindow);

    mainWindow.setCentralWidget(centralWidget);

    mainWindow.setFixedSize(960, 440);
    mainWindow.show();
    return app.exec();
}
