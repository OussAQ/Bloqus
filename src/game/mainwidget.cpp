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
    setGeometry(100, 100, 500, 600);
    // showMaximized();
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

    connect(_bloqus_widget, &BloqusWidget::errorMessage, this, &MainWidget::onError);
    connect(_bloqus_widget, &BloqusWidget::playerActionRejected, this, &MainWidget::onError);
    connect(_bloqus_widget, &BloqusWidget::playerMoveRejected, this, &MainWidget::onError);
    connect(_bloqus_widget, &BloqusWidget::currentPlayerChanged, this, &MainWidget::onPlayerChanged);
}

void MainWidget::onStartGameButtonClicked()
{
    _step_by_step_game = false;

    _bloqus_widget->newGame(4);
    _bloqus_widget->addPlayer("Alain", BloqusWidget::ALLOWED_TIME_5_MINUTES);
    _bloqus_widget->addPlayer("Karim", BloqusWidget::ALLOWED_TIME_5_MINUTES);
    _bloqus_widget->addPlayer("Régis", BloqusWidget::ALLOWED_TIME_5_MINUTES);
    _bloqus_widget->addPlayer("Hélène", BloqusWidget::ALLOWED_TIME_5_MINUTES);
    _bloqus_widget->startGame();
}

void MainWidget::onStepByStepGameButtonClicked()
{
    _step_by_step_game = true;
    _test_round = 0;

    _bloqus_widget->newGame(4);
    _alain = _bloqus_widget->addExternalPlayer("Alain", BloqusWidget::ALLOWED_TIME_5_MINUTES);
    _karim = _bloqus_widget->addExternalPlayer("Karim", BloqusWidget::ALLOWED_TIME_5_MINUTES);
    _regis = _bloqus_widget->addExternalPlayer("Régis", BloqusWidget::ALLOWED_TIME_5_MINUTES);
    _clara = _bloqus_widget->addExternalPlayer("Clara", BloqusWidget::ALLOWED_TIME_5_MINUTES);
    qDebug() << "Alain (" << _alain << "), Karim (" << _karim << "), Régis (" << _regis << "), Clara (" << _clara << ")";
    _bloqus_widget->startGame();
}

void MainWidget::onPlayerChanged(Bloqus::Game::Player_Id newPID)
{
    if (not _step_by_step_game) {
        return;
    }

    switch (_test_round) {
    case 0:
        qDebug() << "Alain plays";
        _bloqus_widget->playerPlayMove(_alain, Bloqus::Game::Tetra_O, 0, 0);
        break;
    case 1:
        qDebug() << "Karim plays";
        _bloqus_widget->playerPlayMove(_karim, Bloqus::Game::Tetra_O, 0, 18);
        break;
    case 2:
        qDebug() << "Regis plays";
        _bloqus_widget->playerPlayMove(_regis, Bloqus::Game::Tetra_I, 19, 16);
        break;
    case 3:
        qDebug() << "Clara plays";
        /* Bottom-left player applies by default a Vertical flip on its pieces */
        _bloqus_widget->playerFlipPiece(_clara, Bloqus::Game::Penta_W, Qt::Vertical);
        _bloqus_widget->playerPlayMove(_clara, Bloqus::Game::Penta_W, 17, 0);
        break;
    case 4:
        qDebug() << "Alain plays";
        /* The given position refers to the coordinates of the of the first square of the
         * piece on the first row (see bloqus_game_piece.cpp) */
        _bloqus_widget->playerPlayMove(_alain, Bloqus::Game::Tetra_L, 2, 1);
        break;
    case 5:
        qDebug() << "Karim plays";
        /* Top-right player applies by default a Horizontal flip on its pieces */
        _bloqus_widget->playerFlipPiece(_karim, Bloqus::Game::Penta_F, Qt::Horizontal);
        _bloqus_widget->playerPlayMove(_karim, Bloqus::Game::Penta_F, 2, 16);
        break;
    case 6:
        qDebug() << "Regis plays";
        break;
    case 7:
        qDebug() << "Clara plays";
        break;
    default:
        qDebug() << "No action to play";
        break;
    }
    _test_round += 1;
}

void MainWidget::onCloseBloqusButtonClicked()
{
    _bloqus_widget->closeWin();
}

void MainWidget::onError(QString message) {
    qDebug() << "mainwidget:" << message;
}
