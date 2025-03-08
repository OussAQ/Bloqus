#include "arena_manager.h"

#include <QMessageBox>
#include <QFileInfo>
#include <QDebug>
#include <QProcess>
#include <algorithm>
#include <QFileDialog>
#include <QDir>
#include <QInputDialog>
#include <QLineEdit>

#include "bloqus_game_player.h"  

ArenaManager::ArenaManager(QWidget *parent) : QMainWindow(parent) {
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    mainLayout = new QHBoxLayout(centralWidget);

    QVBoxLayout *leftLayout = new QVBoxLayout();
    mainLayout->addLayout(leftLayout, 1);

    QLabel *playerLabel = new QLabel("Player selection:");
    leftLayout->addWidget(playerLabel);

    playerList = new QListWidget();
    leftLayout->addWidget(playerList);

    addPlayerBtn = new QPushButton("Add Player");
    addPlayerBtn->setStyleSheet("background-color: green; color: white;");
    leftLayout->addWidget(addPlayerBtn);
    connect(addPlayerBtn, &QPushButton::clicked, this, &ArenaManager::onAddPlayerButtonClicked);

    QLabel *logLabel = new QLabel("Log output:");
    leftLayout->addWidget(logLabel);

    _logOutput = new QTextEdit();
    _logOutput->setReadOnly(true);
    leftLayout->addWidget(_logOutput);

    QPushButton *startMatchBtn = new QPushButton("Start Match");
    startMatchBtn->setStyleSheet("background-color: blue; color: white; font-size: 16px;");
    leftLayout->addWidget(startMatchBtn);
    connect(startMatchBtn, &QPushButton::clicked, this, &ArenaManager::onStartMatchButtonClicked);

    QPushButton *stopMatchBtn = new QPushButton("Stop Match");
    stopMatchBtn->setStyleSheet("background-color: red; color: white; font-size: 16px;");
    leftLayout->addWidget(stopMatchBtn);
    connect(stopMatchBtn, &QPushButton::clicked, this, &ArenaManager::onStopMatchButtonClicked);

    _bloqus_widget = new BloqusWidget();
    _bloqus_widget->displayWaitingBoard(4);
    mainLayout->addWidget(_bloqus_widget, 3);

    connect(_bloqus_widget, &BloqusWidget::gameEnds, this, &ArenaManager::onGameEnded);
}

void ArenaManager::onAddPlayerButtonClicked() {
    QString filePath = QFileDialog::getOpenFileName(
        this,
        "Select Player Executable",
        QDir::homePath(),
        "All Files (*)"
    );

    if (!filePath.isEmpty()) {
        QFileInfo fileInfo(filePath);
        if (fileInfo.isExecutable()) {
            bool ok;
            QString customName = QInputDialog::getText(
                this, "Enter Player Name", "Player Name:", QLineEdit::Normal, fileInfo.baseName(), &ok);

            if (!ok || customName.isEmpty()) {
                qDebug() << "Player name input canceled.";
                return;
            }

            playerExecutables[customName] = filePath;
            playerList->addItem("✔ " + customName);
            qDebug() << "Added external player:" << customName << " -> " << filePath;
        } else {
            QMessageBox::warning(this, "Invalid File", "The selected file is not executable.");
        }
    }
}

void ArenaManager::onStartMatchButtonClicked() {
    addPlayerBtn->setEnabled(false);
    _bloqus_widget->newGame(4);  

    int playerCount = playerList->count();
    int externalPlayerCount = 0;

    for (int i = 0; i < playerCount; i++) {
        QString playerName = playerList->item(i)->text().mid(2); 
        
        if (playerExecutables.contains(playerName)) {
            Bloqus::Game::Player_Id playerId = _bloqus_widget->addExternalPlayer(playerName, BloqusWidget::ALLOWED_TIME_5_MINUTES);
            
            if (playerId != Bloqus::Game::Player_Id::No_Player) {
                QProcess *process = new QProcess(this);
                process->setProgram(playerExecutables[playerName]);
                process->setArguments({});
                process->start();
                
                externalPlayerProcesses[playerId] = process;
                externalPlayerCount++;

                connect(process, &QProcess::readyReadStandardError, this, &ArenaManager::onExternalPlayerDebugMessageReceived);
                connect(process, &QProcess::readyReadStandardOutput, this, &ArenaManager::onExternalPlayerMoveReceived);

                qDebug() << "External player started:" << playerName << " (ID:" << playerId << ")";
            } else {
                qDebug() << "Failed to add external player:" << playerName;
            }
        }
    }

    for (int i = externalPlayerCount; i < 4; i++) {
        QString aiPlayerName = "AI_Player_" + QString::number(i + 1);
        _bloqus_widget->addComputerPlayer(aiPlayerName, BloqusWidget::ALLOWED_TIME_5_MINUTES);
        qDebug() << "AI Player added:" << aiPlayerName;
    }

    connect(_bloqus_widget, &BloqusWidget::currentPlayerChanged, this, &ArenaManager::onExternalPlayerMoveRequested);
    _bloqus_widget->startGame();
    qDebug() << "Match started with" << externalPlayerCount << "external players and" << (4 - externalPlayerCount) << "AI players.";

    QTimer::singleShot(1000, this, [this]() {
        Bloqus::Game::Player_Id currentPID = _bloqus_widget->getGame()->currentPlayer();
        qDebug() << "First player turn: " << currentPID;
        
        if (_bloqus_widget->getGame()->player(currentPID)->isExternal()) {
            qDebug() << "Requesting move for first external player.";
            onExternalPlayerMoveRequested(currentPID);
        }
    });
}

void ArenaManager::onStopMatchButtonClicked() {
    qDebug() << "Arrêt du match demandé...";
    addPlayerBtn->setEnabled(true);

    if (!_bloqus_widget) {
        qDebug() << "_bloqus_widget est NULL, impossible d'arrêter le match.";
        return;
    }

    disconnect(_bloqus_widget, &BloqusWidget::gameEnds, this, &ArenaManager::onGameEnded);

    _bloqus_widget->stopGame();
    qDebug() << "Le jeu a été arrêté.";

    for (auto process : externalPlayerProcesses) {
        if (process) {
            process->kill();
            process->waitForFinished();
            delete process;  
        }
    }
    externalPlayerProcesses.clear();
    qDebug() << "Tous les processus des joueurs externes ont été supprimés.";

    playerList->clear();
    playerExecutables.clear();
    qDebug() << "Liste des joueurs réinitialisée.";

    delete _bloqus_widget;  
    _bloqus_widget = new BloqusWidget();  
    _bloqus_widget->displayWaitingBoard(4);  

    mainLayout->addWidget(_bloqus_widget, 3);  
    qDebug() << "Plateau de jeu réinitialisé.";

    connect(_bloqus_widget, &BloqusWidget::gameEnds, this, &ArenaManager::onGameEnded);

    QMessageBox::information(this, "Match Stopped", "Le match a été arrêté et le jeu a été réinitialisé.");
}

void ArenaManager::onGameEnded() {
    qDebug() << "onGameEnded() triggered";
    addPlayerBtn->setEnabled(true);

    if (!_bloqus_widget) {
        qDebug() << "Error: _bloqus_widget is NULL!";
        return;
    }

    int totalPlayers = _bloqus_widget->getNumberOfPlayers();
    qDebug() << "Total players in game:" << totalPlayers;

    QString result = "Game Over!\n\nScores:\n";
    QVector<QPair<QString, int>> scores;

    for (int i = 0; i < totalPlayers; ++i) {
        Bloqus::Game::Player_Id playerId = Bloqus::Game::indexToPlayerId(i);

        qDebug() << "Checking Player ID:" << playerId;

        Bloqus::Game::Player* player = _bloqus_widget->getPlayer(playerId);
        if (!player) {
            qDebug() << "Error: Player object is NULL for Player ID:" << playerId;
            continue;
        }

        QString playerName = player->nickname();
        unsigned int score = player->points();

        qDebug() << "Player:" << playerName << "Score:" << score;
        scores.append(qMakePair(playerName, score));
    }

    std::sort(scores.begin(), scores.end(), [](const QPair<QString, int> &a, const QPair<QString, int> &b) {
        return a.second > b.second;
    });

    for (const auto &entry : scores) {
        result += entry.first + ": " + QString::number(entry.second) + "\n";
    }

    qDebug() << "Displaying final scores.";
    QMessageBox::information(this, "Game Over", result);
}

void ArenaManager::onExternalPlayerMoveRequested(Bloqus::Game::Player_Id playerId) {
    if (!_bloqus_widget->getPlayer(playerId)->isExternal()) {
        return;
    }

    qDebug("player about to playy");
    if (!externalPlayerProcesses.contains(playerId)) {
        qDebug() << "Error: Move requested for non-existent external player!";
        return;
    }

    QProcess *process = externalPlayerProcesses[playerId];
    if (process) {
        QString moveRequest = "MOVE_REQUEST\n";
        process->write(moveRequest.toUtf8());
        process->waitForBytesWritten();

        if (process->waitForReadyRead(10000)) {
            qDebug() << "Sent MOVE_REQUEST to external player:" << process->program();
            return;
        }
        qDebug() << "Player" << playerId << "failed to respond in time";
    }
}

void ArenaManager::onExternalPlayerMoveReceived() {
    QProcess *process = qobject_cast<QProcess*>(sender());
    if (!process) {
        qDebug() << "Error: Received move from NULL process!";
        return;
    }

    QString response = process->readLine().trimmed();
    qDebug() << "Received response from external player:" << response;

    if (response.isEmpty()) {
        qDebug() << "Error: Empty move response!";
        return;
    }

    QStringList moveData = response.split(" ");
    if (moveData.size() < 5) {
        qDebug() << "Error: Invalid move format! Expected format: ID Row Col Rotations Flips";
        return;
    }

    bool ok0, ok1, ok2, ok3, ok4;
    int piece_id = moveData[0].toInt(&ok0);
    if (piece_id == 0) {
        qDebug() << "Invalid piece id";
        return;
    }
    int row = moveData[1].toInt(&ok1);
    int col = moveData[2].toInt(&ok2);
    int rotations = moveData[3].toInt(&ok3);
    int flips = moveData[4].toInt(&ok4);
    if (!ok0 || !ok1 || !ok2 || !ok3 || !ok4) {
        qDebug() << "Error: Invalid data: " << moveData;
        return;
    }


    Bloqus::Game::Player_Id playerId = externalPlayerProcesses.keys(process)[0];
    if (playerId == Bloqus::Game::Player_Id::No_Player) {
        qDebug() << "Error: Invalid Player ID: " << playerId;
        return;
    }

    switch (flips) {
    case ArenaManager::PIECE_FLIP_NONE:
        break;
    case ArenaManager::PIECE_FLIP_HORIZONTAL:
        _bloqus_widget->playerFlipPiece(playerId, (Bloqus::Game::Piece_Shape)piece_id, Qt::Horizontal);
        break;
    case ArenaManager::PIECE_FLIP_VERTICAL:
        _bloqus_widget->playerFlipPiece(playerId, (Bloqus::Game::Piece_Shape)piece_id, Qt::Vertical);
        break;
    case ArenaManager::PIECE_FLIP_BOTH:
        _bloqus_widget->playerFlipPiece(playerId, (Bloqus::Game::Piece_Shape)piece_id, Qt::Horizontal);
        _bloqus_widget->playerFlipPiece(playerId, (Bloqus::Game::Piece_Shape)piece_id, Qt::Vertical);
        break;
    default:
        qDebug() << "Invalid flip given by player" << playerId << ". No flip applied";
        break;
    }

    _bloqus_widget->playerRotatePieceClockwise(playerId, (Bloqus::Game::Piece_Shape)piece_id, rotations);
    _bloqus_widget->playerPlayMove(playerId, (Bloqus::Game::Piece_Shape)piece_id, row, col);
}

void ArenaManager::onExternalPlayerDebugMessageReceived() {
    QProcess *process = qobject_cast<QProcess*>(sender());
    if (!process) {
        qDebug() << "Error: Received move from NULL process!";
        return;
    }

    _logOutput->append(process->readAllStandardError());
}

