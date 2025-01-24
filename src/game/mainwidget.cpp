#include "mainwidget.h"
#include "bloqus_widget.h"

#include <QWidget>
#include <QObject>
#include <QWidget>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QMenuBar>
#include <QMessageBox>
#include <QLabel>
#include <QString>
#include <QLineEdit>
#include <QPushButton>
#include <QComboBox>
#include <QButtonGroup>

MainWidget::MainWidget(QWidget *parent) : QMainWindow(parent)
{
    setGeometry(100, 100, 800, 600);
    showMaximized();
    setWindowTitle("Bloqus Arena");
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *vBox = new QVBoxLayout(centralWidget);

    _bloqus_widget = new BloqusWidget();
    _bloqus_widget->displayWaitingBoard(4);
    vBox->addWidget(_bloqus_widget);
    connect(_bloqus_widget, SIGNAL(errorMessage(QString)), this, SLOT(onError(QString)));

    QPushButton *startGameButton = new QPushButton("Start game");
    vBox->addWidget(startGameButton);
    connect(startGameButton, &QPushButton::clicked, this, &MainWidget::onStartGameButtonClicked);

    QPushButton *stepByStepGameButton = new QPushButton("Step by step game");
    vBox->addWidget(stepByStepGameButton);
    connect(stepByStepGameButton, &QPushButton::clicked, this, &MainWidget::onStepByStepGameButtonClicked);

    QPushButton *closeBloqusButton = new QPushButton("Close Bloqus");
    vBox->addWidget(closeBloqusButton);
    connect(closeBloqusButton, &QPushButton::clicked, this, &MainWidget::onCloseBloqusButtonClicked);
}

void MainWidget::onStartGameButtonClicked()
{
    _bloqus_widget->newGame(4);
    _bloqus_widget->addPlayer("Alain", BloqusWidget::ALLOWED_TIME_5_MINUTES);
    _bloqus_widget->addPlayer("Karim", BloqusWidget::ALLOWED_TIME_5_MINUTES);
    _bloqus_widget->addPlayer("Régis", BloqusWidget::ALLOWED_TIME_5_MINUTES);
    _bloqus_widget->addPlayer("Hélène", BloqusWidget::ALLOWED_TIME_5_MINUTES);
    _bloqus_widget->startGame();
}

void MainWidget::onStepByStepGameButtonClicked()
{

}

void MainWidget::onCloseBloqusButtonClicked()
{
    _bloqus_widget->closeWin();
}

void MainWidget::onError(QString message) {
    qDebug() << message;
}
