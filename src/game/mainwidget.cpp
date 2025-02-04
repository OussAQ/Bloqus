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
    _bloqus_widget->addComputerPlayer("Alain", BloqusWidget::ALLOWED_TIME_5_MINUTES);
    _bloqus_widget->addComputerPlayer("Karim", BloqusWidget::ALLOWED_TIME_5_MINUTES);
    _bloqus_widget->addComputerPlayer("Régis", BloqusWidget::ALLOWED_TIME_5_MINUTES);
    _bloqus_widget->addComputerPlayer("Hélène", BloqusWidget::ALLOWED_TIME_5_MINUTES);
    _bloqus_widget->startGame();
}

void MainWidget::onStepByStepGameButtonClicked()
{
    _step_by_step_game = true;
    _test_round = 0;

    _bloqus_widget->newGame(1);
    _alain = _bloqus_widget->addExternalPlayer("Alain", BloqusWidget::ALLOWED_TIME_5_MINUTES);
    //_karim = _bloqus_widget->addExternalPlayer("Karim", BloqusWidget::ALLOWED_TIME_5_MINUTES);
    //_regis = _bloqus_widget->addExternalPlayer("Régis", BloqusWidget::ALLOWED_TIME_5_MINUTES);
    // _clara = _bloqus_widget->addExternalPlayer("Clara", BloqusWidget::ALLOWED_TIME_5_MINUTES);
    //qDebug() << "NEW GAME: Alain (" << _alain << "), Karim (" << _karim << ")";
    _bloqus_widget->startGame();
}

void MainWidget::onPlayerChanged(Bloqus::Game::Player_Id newPID)
{
    if (not _step_by_step_game) {
        return;
    }

    // 1 PLAYER :

    switch (_test_round) {
    case 0:
        qDebug() << "> Alain plays";
        _bloqus_widget->playerPlayMove(_alain, Bloqus::Game::Tetra_O, 0, 0);
        break;
    case 1:
        qDebug() << QString("Scores: 1:%1, 2:%2, 3:%3, 4:%4")
                        .arg(_bloqus_widget->getPoints(_alain));
        qDebug() << "> Alain plays";
        _bloqus_widget->playerPlayMove(_alain, Bloqus::Game::Tetra_L, 2, 1);
        break;
    case 2:
        qDebug() << "> Alain plays";
        _bloqus_widget->playerPlayMove(_alain, Bloqus::Game::Penta_W, 5, 2);
        break;
    default:
        qDebug() << "> No action to play";
        break;
    }
    _test_round += 1;

    // 3 PLAYERS :

    // switch (_test_round) {
    // case 0:
    //     qDebug() << "> Alain plays";
    //     _bloqus_widget->playerPlayMove(_alain, Bloqus::Game::Tetra_O, 0, 0);
    //     break;
    // case 1:
    //     qDebug() << "> Karim plays";
    //     _bloqus_widget->playerPlayMove(_karim, Bloqus::Game::Tetra_O, 0, 18);
    //     break;
    // case 2:
    //     qDebug() << "> Regis plays";
    //     _bloqus_widget->playerPlayMove(_regis, Bloqus::Game::Tetra_I, 19, 16);
    //     break;
    // case 3:
    //     qDebug() << QString("Scores: 1:%1, 2:%2, 3:%3, 4:%4")
    //                     .arg(_bloqus_widget->getPoints(_alain))
    //                     .arg(_bloqus_widget->getPoints(_karim))
    //                     .arg(_bloqus_widget->getPoints(_regis));
    //     qDebug() << "> Alain plays";
    //     _bloqus_widget->playerPlayMove(_alain, Bloqus::Game::Tetra_L, 2, 1);
    //     break;
    // case 4:
    //     qDebug() << "> Karim plays";
    //     /* Top-right player applies by default a Horizontal flip on its pieces */
    //     _bloqus_widget->playerFlipPiece(_karim, Bloqus::Game::Penta_F, Qt::Horizontal);
    //     _bloqus_widget->playerPlayMove(_karim, Bloqus::Game::Penta_F, 2, 16);
    //     break;
    // case 5:
    //     qDebug() << "> Regis plays (rejected move on purpose for testing)";
    //     /* Playing a move should change player even if the move is rejected */
    //     _bloqus_widget->playerPlayMove(_regis, Bloqus::Game::Penta_N, 5, 5);
    //     break;
    // case 8:
    //     qDebug() << "> Alain plays";
    //     _bloqus_widget->playerPlayMove(_alain, Bloqus::Game::Penta_W, 5, 2);
    //     break;
    // case 6:
    //     qDebug() << "> Karim plays";
    //     _bloqus_widget->playerFlipPiece(_karim, Bloqus::Game::Penta_T, Qt::Horizontal);
    //     _bloqus_widget->playerPlayMove(_karim, Bloqus::Game::Penta_T, 1, 13);
    //     break;
    // case 7:
    //     qDebug() << "> Regis plays";
    //     _bloqus_widget->playerPlayMove(_regis, Bloqus::Game::Penta_N, 16, 14);
    //     break;
    // default:
    //     qDebug() << "> No action to play";
    //     break;
    // }
    // _test_round += 1;

    // 4 PLAYERS :

    // switch (_test_round) {
    // case 0:
    //     qDebug() << "> Alain plays";
    //     _bloqus_widget->playerPlayMove(_alain, Bloqus::Game::Tetra_O, 0, 0);
    //     break;
    // case 1:
    //     qDebug() << "> Karim plays";
    //     _bloqus_widget->playerPlayMove(_karim, Bloqus::Game::Tetra_O, 0, 18);
    //     break;
    // case 2:
    //     qDebug() << "> Regis plays";
    //     _bloqus_widget->playerPlayMove(_regis, Bloqus::Game::Tetra_I, 19, 16);
    //     break;
    // case 3:
    //     qDebug() << "> Clara plays";
    //     /* Bottom-left player applies by default a Vertical flip on its pieces */
    //     _bloqus_widget->playerFlipPiece(_clara, Bloqus::Game::Penta_W, Qt::Vertical);
    //     _bloqus_widget->playerPlayMove(_clara, Bloqus::Game::Penta_W, 17, 0);
    //     break;
    // case 4:
    //     qDebug() << QString("Scores: 1:%1, 2:%2, 3:%3, 4:%4")
    //                     .arg(_bloqus_widget->getPoints(_alain))
    //                     .arg(_bloqus_widget->getPoints(_karim))
    //                     .arg(_bloqus_widget->getPoints(_regis))
    //                     .arg(_bloqus_widget->getPoints(_clara));
    //     qDebug() << "> Alain plays";
    //     /* The given position ((2, 1) here) refers to the top-left corner of the
    //      * piece shape (once flip and rotations applied), even if the corner is
    //      * empty (see bloqus_game_piece.cpp) */
    //     _bloqus_widget->playerPlayMove(_alain, Bloqus::Game::Tetra_L, 2, 1);
    //     break;
    // case 5:
    //     qDebug() << "> Karim plays";
    //     /* Top-right player applies by default a Horizontal flip on its pieces */
    //     _bloqus_widget->playerFlipPiece(_karim, Bloqus::Game::Penta_F, Qt::Horizontal);
    //     _bloqus_widget->playerPlayMove(_karim, Bloqus::Game::Penta_F, 2, 16);
    //     break;
    // case 6:
    //     qDebug() << "> Regis plays (rejected move on purpose for testing)";
    //     /* Playing a move should change player even if the move is rejected */
    //     _bloqus_widget->playerPlayMove(_regis, Bloqus::Game::Penta_N, 5, 5);
    //     break;
    // case 7:
    //     qDebug() << "> Clara plays";
    //     _bloqus_widget->playerRotatePieceClockwise(_clara, Bloqus::Game::Penta_I, 1);
    //     _bloqus_widget->playerPlayMove(_clara, Bloqus::Game::Penta_I, 16, 3);
    //     break;
    // case 8:
    //     qDebug() << "> Alain plays";
    //     _bloqus_widget->playerPlayMove(_alain, Bloqus::Game::Penta_W, 5, 2);
    //     break;
    // case 9:
    //     qDebug() << "> Karim plays";
    //     _bloqus_widget->playerFlipPiece(_karim, Bloqus::Game::Penta_T, Qt::Horizontal);
    //     _bloqus_widget->playerPlayMove(_karim, Bloqus::Game::Penta_T, 1, 13);
    //     break;
    // case 10:
    //     qDebug() << "> Regis plays";
    //     _bloqus_widget->playerPlayMove(_regis, Bloqus::Game::Penta_N, 16, 14);
    //     break;
    // case 11:
    //     qDebug() << QString("Scores: 1:%1, 2:%2, 3:%3, 4:%4")
    //                     .arg(_bloqus_widget->getPoints(_alain))
    //                     .arg(_bloqus_widget->getPoints(_karim))
    //                     .arg(_bloqus_widget->getPoints(_regis))
    //                     .arg(_bloqus_widget->getPoints(_clara));
    //     qDebug() << "> Clara plays";
    //     break;
    // default:
    //     qDebug() << "> No action to play";
    //     break;
    // }
    // _test_round += 1;
}

void MainWidget::onCloseBloqusButtonClicked()
{
    _bloqus_widget->closeWidget();
}

void MainWidget::onError(QString message) {
    qDebug() << "mainwidget:" << message;
}
