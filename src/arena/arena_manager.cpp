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
#include <QColor>
#include <QMap>
#include <QFontDatabase>

#include "bloqus_game_piece.h"
#include "bloqus_game_player.h"
#include "bloqus_gui.h"

ArenaManager::ArenaManager(QWidget *parent) : QMainWindow(parent) {
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    _mainLayout = new QHBoxLayout(centralWidget);

    QVBoxLayout *leftLayout = new QVBoxLayout();
    _mainLayout->addLayout(leftLayout, 1);

    QLabel *playerLabel = new QLabel("Player selection:");
    leftLayout->addWidget(playerLabel);

    _playerList = new QListWidget();
    leftLayout->addWidget(_playerList);

    _addPlayerBtn = new QPushButton("Add Player");
    _addPlayerBtn->setStyleSheet("background-color: green; color: white;");
    leftLayout->addWidget(_addPlayerBtn);
    connect(_addPlayerBtn, &QPushButton::clicked, this, &ArenaManager::onAddPlayerButtonClicked);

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

    _bloqusWidget = new BloqusWidget();
    _bloqusWidget->displayWaitingBoard(4);
    _mainLayout->addWidget(_bloqusWidget, 3);

    connect(_bloqusWidget, &BloqusWidget::gameEnds, this, &ArenaManager::onGameEnded);
}

void ArenaManager::onAddPlayerButtonClicked() {
    QString filePath = QFileDialog::getOpenFileName(
        this,
        "Select Player Executable",
        QDir::homePath(),
        "All Files (*)"
    );
    if (filePath.isEmpty()) {
        return;
    }

    QFileInfo fileInfo(filePath);
    if (!fileInfo.isExecutable()) {
        QMessageBox::warning(this, "Invalid File", "The selected file is not executable.");
        return;
    }

    bool ok;
    QString customName = QInputDialog::getText(
        this, "Enter Player Name", "Player Name:", QLineEdit::Normal, fileInfo.baseName(), &ok);

    if (!ok || customName.isEmpty()) {
        qDebug() << "Player name input canceled.";
        return;
    }

    addPlayerFromProgramPath(filePath, customName);
}

void ArenaManager::addPlayerFromProgramPath(const QString &path, const QString &nickname)
{
    _playerExecutables[nickname] = path;
    _playerList->addItem("✔ " + nickname);
    qDebug() << "Added external player:" << nickname << " -> " << path;
}

void ArenaManager::onStartMatchButtonClicked() {
    _addPlayerBtn->setEnabled(false);
    _bloqusWidget->newGame(4);

    int playerCount = _playerList->count();
    int externalPlayerCount = 0;

    for (int i = 0; i < playerCount; i++) {
        QString playerName = _playerList->item(i)->text().mid(2);
        
        if (_playerExecutables.contains(playerName)) {
            Bloqus::Game::Player_Id playerId = _bloqusWidget->addExternalPlayer(playerName, BloqusWidget::ALLOWED_TIME_5_MINUTES);
            
            if (playerId != Bloqus::Game::Player_Id::No_Player) {
                QProcess *process = new QProcess(this);
                process->setProgram(_playerExecutables[playerName]);
                process->setArguments({});
                process->start();
                
                _externalPlayerProcesses[playerId] = process;
                externalPlayerCount++;

                connect(process, &QProcess::readyReadStandardError, this, &ArenaManager::onExternalPlayerDebugMessageReceived);
                connect(process, &QProcess::readyReadStandardOutput, this, &ArenaManager::onExternalPlayerMoveReceived);

                qDebug() << "External player started:" << playerName << " (ID:" << playerId << ")";

                _playerNeedsInitialData[playerId] = true;
                _playerLastMove[playerId] = playerNoLastMove();
            } else {
                qDebug() << "Failed to add external player:" << playerName;
            }
        }
    }

    for (int i = externalPlayerCount; i < 4; i++) {
        QString aiPlayerName = "AI_Player_" + QString::number(i + 1);
        _bloqusWidget->addComputerPlayer(aiPlayerName, BloqusWidget::ALLOWED_TIME_5_MINUTES);
        qDebug() << "AI Player added:" << aiPlayerName;
    }

    connect(_bloqusWidget, &BloqusWidget::currentPlayerChanged, this, &ArenaManager::onExternalPlayerMoveRequested);
    qDebug() << "Starting match with" << externalPlayerCount << "external players and" << (4 - externalPlayerCount) << "AI players.";
    _bloqusWidget->startGame();

    QTimer::singleShot(1000, this, [this]() {
        Bloqus::Game::Player_Id currentPID = _bloqusWidget->getGame()->currentPlayer();
        qDebug() << "First player turn: " << currentPID;
        
        if (_bloqusWidget->getGame()->player(currentPID)->isExternal()) {
            qDebug() << "Requesting move for first external player.";
            onExternalPlayerMoveRequested(currentPID);
        }
    });
}

QString ArenaManager::playerNoLastMove() const
{
    return QString("-1 -1 -1 -1 -1");
}

void ArenaManager::onStopMatchButtonClicked() {
    qDebug() << "Arrêt du match demandé...";
    _addPlayerBtn->setEnabled(true);

    if (!_bloqusWidget) {
        qDebug() << "   _bloqusWidget est NULL, impossible d'arrêter le match.";
        return;
    }

    disconnect(_bloqusWidget, &BloqusWidget::gameEnds, this, &ArenaManager::onGameEnded);
    disconnect(_bloqusWidget, &BloqusWidget::playerActionRejected, this, &ArenaManager::onPlayerActionRejected);
    disconnect(_bloqusWidget, &BloqusWidget::playerMoveRejected, this, &ArenaManager::onPlayerMoveRejected);

    _bloqusWidget->stopGame();
    qDebug() << "   Le jeu a été arrêté.";

    for (QProcess *process : _externalPlayerProcesses) {
        if (process) {
            process->kill();
            process->waitForFinished();
            delete process;  
        }
    }
    _externalPlayerProcesses.clear();
    qDebug() << "   Tous les processus des joueurs externes ont été supprimés.";

    _playerList->clear();
    _playerExecutables.clear();
    qDebug() << "   Liste des joueurs réinitialisée.";

    delete _bloqusWidget;
    _bloqusWidget = new BloqusWidget();
    _bloqusWidget->displayWaitingBoard(4);

    _mainLayout->addWidget(_bloqusWidget, 3);
    qDebug() << "   Plateau de jeu réinitialisé.";

    connect(_bloqusWidget, &BloqusWidget::gameEnds, this, &ArenaManager::onGameEnded);
    connect(_bloqusWidget, &BloqusWidget::playerActionRejected, this, &ArenaManager::onPlayerActionRejected);
    connect(_bloqusWidget, &BloqusWidget::playerMoveRejected, this, &ArenaManager::onPlayerMoveRejected);

    QMessageBox::information(this, "Match Stopped", "Le match a été arrêté et le jeu a été réinitialisé.");
}

void ArenaManager::onGameEnded() {
    qDebug() << "onGameEnded() triggered";
    _addPlayerBtn->setEnabled(true);

    if (!_bloqusWidget) {
        qDebug() << "Error: _bloqusWidget is NULL!";
        return;
    }

    int totalPlayers = _bloqusWidget->getNumberOfPlayers();
    qDebug() << "Total players in game:" << totalPlayers;

    QString result = "Game Over!\n\nScores:\n";
    QVector<QPair<QString, int>> scores;

    for (int i = 0; i < totalPlayers; ++i) {
        Bloqus::Game::Player_Id playerId = Bloqus::Game::indexToPlayerId(i);

        qDebug() << "Checking Player ID:" << playerId;

        Bloqus::Game::Player* player = _bloqusWidget->getPlayer(playerId);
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

    for (const QPair<QString, int> &entry : scores) {
        result += entry.first + ": " + QString::number(entry.second) + "\n";
    }

    qDebug() << "Displaying final scores.";
    QMessageBox::information(this, "Game Over", result);
}

void ArenaManager::sendInitialGameDataToPlayer(Bloqus::Game::Player_Id playerId) {
    QProcess *process = _externalPlayerProcesses[playerId];
    if (!process) {
        qDebug() << "ERROR: Could not send initial data to player " << playerId << " (null process)";
        return;
    }

    QString data;

    unsigned number_of_players = _bloqusWidget->getNumberOfPlayers();
    data += QString("%1 %2\n").arg(number_of_players).arg(playerId);

    unsigned height = 20;
    unsigned width = 20;
    data += QString("%1 %2\n").arg(height).arg(width);

    data += QString("1##################2\n");
    for (unsigned i = 0; i < 18; i++) {
        data += QString("####################\n");
    }
    data += QString("4##################3\n");

    QVector<Bloqus::Game::Piece*> pieces = _bloqusWidget->getPlayer(playerId)->availablePieces();
    data += QString("%1\n").arg(pieces.size());

    for (unsigned int i = 0; i < pieces.size(); i++) {
        data += QString("%1 %2 %3\n")
                    .arg(pieces.at(i)->pieceShape())
                    .arg(pieces.at(i)->nbRows())
                    .arg(pieces.at(i)->nbCols()
        );
        data += pieces.at(i)->getPieceAsString();
    }

    sendDataToPlayer(playerId, data);
    _playerNeedsInitialData[playerId] = false;
}

void ArenaManager::sendDataToPlayer(Bloqus::Game::Player_Id playerId, const QString &data) {
    if (!_bloqusWidget->getPlayer(playerId)->isExternal()) {
        return;
    }

    if (!_externalPlayerProcesses.contains(playerId)) {
        qDebug() << "Error: Data send requested for non-existent external player!";
        return;
    }

    QProcess *process = _externalPlayerProcesses[playerId];
    if (process) {
        process->write(data.toUtf8());
    }
}

void ArenaManager::onExternalPlayerMoveRequested(Bloqus::Game::Player_Id playerId) {
    if (!_bloqusWidget->getPlayer(playerId)->isExternal()) {
        return;
    }
    if (!_externalPlayerProcesses.contains(playerId)) {
        qDebug() << "Error: Move requested for non-existent external player!";
        return;
    }

    if (_playerNeedsInitialData[playerId]) {
        sendInitialGameDataToPlayer(playerId);
    }

    QString data = QString("MOVE_REQUEST\n");
    for (auto pid : _playerLastMove.keys()) {
        data += QString::number(pid) + ": " + _playerLastMove[pid] + "\n";
    }

    sendDataToPlayer(playerId, data);
}

void ArenaManager::onExternalPlayerMoveReceived() {
    QProcess *process = qobject_cast<QProcess*>(sender());
    if (!process) {
        qDebug() << "Error: Received move from NULL process!";
        return;
    }

    Bloqus::Game::Player_Id playerId = _externalPlayerProcesses.keys(process)[0];
    if (playerId == Bloqus::Game::Player_Id::No_Player) {
        qDebug() << "Error: Invalid Player ID: " << playerId;
        return;
    }

    QString response = process->readLine().trimmed();
    qDebug() << "Received response from external player:" << response;

    if (response.isEmpty()) {
        qDebug() << "Error: Empty move response!";
        _playerLastMove[playerId] = playerNoLastMove();
        return;
    }

    QStringList moveData = response.split(" ");
    if (moveData.size() < 5) {
        qDebug() << "Error: Invalid move format! Expected format: ID Row Col Rotations Flips";
        _playerLastMove[playerId] = playerNoLastMove();
        return;
    }

    bool ok0, ok1, ok2, ok3, ok4;
    int piece_id = moveData[0].toInt(&ok0);
    if (piece_id == 0) {
        qDebug() << "Invalid piece id";
        _playerLastMove[playerId] = playerNoLastMove();
        return;
    }
    int row = moveData[1].toInt(&ok1);
    int col = moveData[2].toInt(&ok2);
    int rotations = moveData[3].toInt(&ok3);
    int flips = moveData[4].toInt(&ok4);
    if (!ok0 || !ok1 || !ok2 || !ok3 || !ok4) {
        qDebug() << "Error: Invalid data: " << moveData;
        _playerLastMove[playerId] = playerNoLastMove();
        return;
    }

    switch (flips) {
    case ArenaManager::PIECE_FLIP_NONE:
        break;
    case ArenaManager::PIECE_FLIP_HORIZONTAL:
        _bloqusWidget->playerFlipPiece(playerId, (Bloqus::Game::Piece_Shape)piece_id, Qt::Horizontal);
        break;
    case ArenaManager::PIECE_FLIP_VERTICAL:
        _bloqusWidget->playerFlipPiece(playerId, (Bloqus::Game::Piece_Shape)piece_id, Qt::Vertical);
        break;
    case ArenaManager::PIECE_FLIP_BOTH:
        _bloqusWidget->playerFlipPiece(playerId, (Bloqus::Game::Piece_Shape)piece_id, Qt::Horizontal);
        _bloqusWidget->playerFlipPiece(playerId, (Bloqus::Game::Piece_Shape)piece_id, Qt::Vertical);
        break;
    default:
        qDebug() << "Invalid flip given by player" << playerId << ". No flip applied";
        _playerLastMove[playerId] = playerNoLastMove();
        break;
    }

    _bloqusWidget->playerRotatePieceClockwise(playerId, (Bloqus::Game::Piece_Shape)piece_id, rotations);
    _bloqusWidget->playerPlayMove(playerId, (Bloqus::Game::Piece_Shape)piece_id, row, col);

    _playerLastMove[playerId] = QString::number(piece_id) + " " +
                                QString::number(row) + " " +
                                QString::number(col) + " " +
                                QString::number(rotations) + " " +
                                QString::number(flips);
}

void ArenaManager::onExternalPlayerDebugMessageReceived() {
    QProcess *process = qobject_cast<QProcess*>(sender());
    if (!process) {
        qDebug() << "Error: Received move from NULL process!";
        return;
    }

    Bloqus::Game::Player_Id playerId = _externalPlayerProcesses.keys(process)[0];
    if (playerId == Bloqus::Game::Player_Id::No_Player) {
        qDebug() << "Error: Invalid Player ID: " << playerId;
        return;
    }

    QColor playerColor = Bloqus::Gui::Defaults::playerColor(playerId);
    _logOutput->setTextColor(playerColor);
    _logOutput->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    _logOutput->setFontPointSize(7);
    _logOutput->append(process->readAllStandardError());
}

void ArenaManager::onPlayerActionRejected(const QString &message, Bloqus::Game::Player_Id playerId)
{
    _playerLastMove[playerId] = playerNoLastMove();
    _logOutput->setTextColor(Qt::black);
    _logOutput->append(QString("ERROR: ") + message);
}

void ArenaManager::onPlayerMoveRejected(const QString &message, Bloqus::Game::Player_Id playerId)
{
    _playerLastMove[playerId] = playerNoLastMove();
    _logOutput->setTextColor(Qt::black);
    _logOutput->append(QString("ERROR: ") + message);
}
