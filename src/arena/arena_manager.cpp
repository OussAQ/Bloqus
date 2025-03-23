#include "arena_manager.h"

#include <QMessageBox>
#include <QFileInfo>
#include <QDebug>
#include <QProcess>
#include <QProcessEnvironment>
#include <algorithm>
#include <QFileDialog>
#include <QDir>
#include <QInputDialog>
#include <QLineEdit>
#include <QColor>
#include <QVariant>
#include <QCoreApplication>
#include <QMap>
#include <QFontDatabase>

#include "bloqus_game_piece.h"
#include "bloqus_game_player.h"
#include "bloqus_gui.h"

ArenaManager::ArenaManager(QWidget *parent) : QWidget(parent), _tournamentMode(false), _matchDone(false) {
    initializeUI(true);
}

ArenaManager::ArenaManager(const QVector<QPair<QString, QString>>& players, QWidget *parent) 
    : QWidget(parent), _tournamentMode(true), _matchDone(false) {
    
    initializeUI(false);
    
    for (const auto& player : players) {
        QString playerName = player.first;
        QString playerPath = player.second;
        
        _playerExecutables[playerName] = playerPath;
        _scores[playerName] = 0;
    }
    
    QTimer::singleShot(100, this, &ArenaManager::onStartMatchButtonClicked);
}

void ArenaManager::initializeUI(bool showPlayerSelection) {
    this->setStyleSheet(
        "QWidget { "
        "   background-color: #f5f5f5; "
        "   font-family: 'Segoe UI', Arial, sans-serif; "
        "} "
        "QLabel { "
        "   font-size: 14px; "
        "   font-weight: bold; "
        "   color: #333333; "
        "   margin-top: 10px; "
        "} "
        "QListWidget { "
        "   border: 1px solid #cccccc; "
        "   border-radius: 6px; "
        "   background-color: white; "
        "   padding: 5px; "
        "} "
        "QTextEdit { "
        "   border: 1px solid #cccccc; "
        "   border-radius: 6px; "
        "   background-color: white; "
        "   padding: 5px; "
        "   font-family: Consolas, monospace; "
        "} "
        "QPushButton { "
        "   border-radius: 6px; "
        "   padding: 8px 16px; "
        "   font-weight: bold; "
        "   border: none; "
        "} "
    );

    _mainLayout = new QHBoxLayout(this);
    _mainLayout->setContentsMargins(20, 20, 20, 20);
    _mainLayout->setSpacing(20);
    setLayout(_mainLayout);  

    QVBoxLayout *leftLayout = new QVBoxLayout();
    leftLayout->setSpacing(12);
    _mainLayout->addLayout(leftLayout, 1);

    if (showPlayerSelection) {
        QLabel *playerLabel = new QLabel("Player Selection", this);
        playerLabel->setStyleSheet("font-size: 16px; color: #333333; margin-bottom: 5px;");
    leftLayout->addWidget(playerLabel);

        _playerList = new QListWidget(this);
        _playerList->setMinimumHeight(150);
    leftLayout->addWidget(_playerList);

        QHBoxLayout* buttonsLayout = new QHBoxLayout();
        buttonsLayout->setSpacing(10); 
        
        _addPlayerBtn = new QPushButton("Add External Player", this);
        _addPlayerBtn->setStyleSheet(
            "background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 rgb(100, 100, 255), stop:1 rgb(64, 64, 255)); "
            "color: white; "
            "border-radius: 6px; "
            "font-weight: bold; "
            "padding: 8px 16px;"
        );
        _addPlayerBtn->setCursor(Qt::PointingHandCursor); 
        buttonsLayout->addWidget(_addPlayerBtn);
    connect(_addPlayerBtn, &QPushButton::clicked, this, &ArenaManager::onAddPlayerButtonClicked);

        _addAIBtn = new QPushButton("Add AI Player", this);
        _addAIBtn->setStyleSheet(
            "background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 rgb(30, 230, 30), stop:1 rgb(0, 208, 0)); "
            "color: white; "
            "border-radius: 6px; "
            "font-weight: bold; "
            "padding: 8px 16px;"
        );
        _addAIBtn->setCursor(Qt::PointingHandCursor);
        buttonsLayout->addWidget(_addAIBtn);
        connect(_addAIBtn, &QPushButton::clicked, this, &ArenaManager::onAddAIButtonClicked);
        
        leftLayout->addLayout(buttonsLayout);
        leftLayout->addSpacing(10);
    }

    QLabel *logLabel = new QLabel("Game Log", this);
    logLabel->setStyleSheet("font-size: 16px; color: #333333; margin-bottom: 5px;");
    leftLayout->addWidget(logLabel);

    _logOutput = new QTextEdit(this);
    _logOutput->setReadOnly(true);
    _logOutput->setStyleSheet(
        "background-color: #fafafa; "
        "border: 1px solid #cccccc; "
        "border-radius: 6px; "
        "font-family: Consolas, monospace; "
        "font-size: 13px; "
        "padding: 10px;"
    );
    leftLayout->addWidget(_logOutput);

    if (!_tournamentMode) {
        QHBoxLayout* gameButtonsLayout = new QHBoxLayout();
        gameButtonsLayout->setSpacing(10);
        leftLayout->addSpacing(10);
        
        _startMatchBtn = new QPushButton("Start Match", this);
        _startMatchBtn->setStyleSheet(
            "background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 rgb(212, 212, 20), stop:1 rgb(192, 192, 0)); "
            "color: black; "
            "font-size: 16px; "
            "font-weight: bold; "
            "border-radius: 6px; "
            "padding: 10px 20px;"
        );
        _startMatchBtn->setCursor(Qt::PointingHandCursor);
        gameButtonsLayout->addWidget(_startMatchBtn);
        connect(_startMatchBtn, &QPushButton::clicked, this, &ArenaManager::onStartMatchButtonClicked);

        _stopMatchBtn = new QPushButton("Stop Match", this);
        _stopMatchBtn->setStyleSheet(
            "background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 rgb(255, 60, 60), stop:1 rgb(255, 0, 0)); "
            "color: white; "
            "font-size: 16px; "
            "font-weight: bold; "
            "border-radius: 6px; "
            "padding: 10px 20px;"
        );
        _stopMatchBtn->setCursor(Qt::PointingHandCursor);
        gameButtonsLayout->addWidget(_stopMatchBtn);
        connect(_stopMatchBtn, &QPushButton::clicked, this, &ArenaManager::onStopMatchButtonClicked);
        
        leftLayout->addLayout(gameButtonsLayout);
    }

    QWidget* rightPanel = new QWidget(this);
    rightPanel->setMinimumSize(500, 500);
    rightPanel->setStyleSheet(
        "background-color: white; "
        "border: 1px solid #dddddd; "
        "border-radius: 10px;"
    );
    _mainLayout->addWidget(rightPanel, 3);
    
    QTimer::singleShot(100, this, [this, rightPanel]() {
        try {
            _bloqusWidget = new BloqusWidget(this);
            if (_bloqusWidget) {
                _mainLayout->replaceWidget(rightPanel, _bloqusWidget);
    _bloqusWidget->displayWaitingBoard(4);
                rightPanel->deleteLater();

    connect(_bloqusWidget, &BloqusWidget::gameEnds, this, &ArenaManager::onGameEnded);
            } else {
                qDebug() << "Failed to create BloqusWidget";
            }
        } catch (const std::exception& e) {
            qDebug() << "Exception creating BloqusWidget: " << e.what();
        }
    });
}

QMap<QString, int> ArenaManager::getScores() const {
    return _scores;
}

bool ArenaManager::isMatchDone() const {
    return _matchDone;
}

void ArenaManager::onAddPlayerButtonClicked() {
    if (_tournamentMode) {
        return;
    }
    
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

    _playerExecutables[customName] = filePath;
    _playerTypes[customName] = PlayerType::External;
    
    QListWidgetItem* item = new QListWidgetItem("[EXT] " + customName);
    item->setForeground(QBrush(QColor(64, 64, 255))); 
    item->setToolTip(filePath);
    
    QFont font = item->font();
    font.setBold(true);
    item->setFont(font);
    
    _playerList->addItem(item);
    
    _logOutput->append("Added external player: " + customName + " -> " + filePath);
    qDebug() << "Added external player:" << customName << " -> " << filePath;
    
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

void ArenaManager::onAddAIButtonClicked() {
    if (_tournamentMode) {
        return;
    }
    
    bool ok;
    QString aiName = QInputDialog::getText(
        this, "Enter AI Name", "AI Name:", QLineEdit::Normal, "AI_Player_" + QString::number(_playerList->count() + 1), &ok);

    if (!ok || aiName.isEmpty()) {
        qDebug() << "AI name input canceled.";
        return;
    }
    
    _playerTypes[aiName] = PlayerType::Computer;
    
    QListWidgetItem* item = new QListWidgetItem("[AI] " + aiName);
    item->setForeground(QBrush(QColor(0, 208, 0))); 
    
    QFont font = item->font();
    font.setBold(true);
    item->setFont(font);
    
    _playerList->addItem(item);
    
    _logOutput->append("Added AI player: " + aiName);
    qDebug() << "Added AI player:" << aiName;
}

void ArenaManager::onStartMatchButtonClicked() {
    _logOutput->clear();
    _logOutput->append("Starting match...");

    if (_tournamentMode) {
        setupGameWithPlayers();
    } else {
        if (_playerList->count() < 2) {
            QMessageBox::warning(this, "Not enough players", "You need at least 2 players to start a match.");
            return;
        }

        setupGameWithPlayers();
    }
}

void ArenaManager::setupGameWithPlayers() {
    _matchDone = false;
    
    _externalPlayerProcesses.clear();
    _playerNeedsInitialData.clear();
    
    int playerCount = _tournamentMode ? _playerExecutables.size() : _playerList->count();
    QStringList playerNames;
    QMap<QString, bool> playerIsExternal;
    
    if (_tournamentMode) {
        playerNames = _playerExecutables.keys();
        for (const QString& name : playerNames) {
            playerIsExternal[name] = true;
        }
    } else {
        for (int i = 0; i < _playerList->count(); i++) {
            QString fullText = _playerList->item(i)->text();
            QString playerName;
            bool isExternal = false;
            
            if (fullText.startsWith("[EXT] ")) {
                playerName = fullText.mid(6);
                isExternal = true;
            } else if (fullText.startsWith("[AI] ")) {
                playerName = fullText.mid(5);
                isExternal = false;
            } else {
                playerName = fullText;
                isExternal = _playerTypes.contains(playerName) && _playerTypes[playerName] == PlayerType::External;
            }

            if (playerId != Bloqus::Game::Player_Id::No_Player && isExternal) {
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
            } 
            
            playerNames.append(playerName);
            playerIsExternal[playerName] = isExternal;
        }
    }
    
    if (!_bloqusWidget) {
        _logOutput->append("Error: BloqusWidget is not initialized");
        return;
    }
    
    _bloqusWidget->newGame(playerCount);
    _logOutput->append("Starting a new game with " + QString::number(playerCount) + " players");
    
    for (int i = 0; i < playerCount; i++) {
        QString playerName = playerNames[i];
        Bloqus::Game::Player_Id playerId;
        
        bool isExternalPlayer = playerIsExternal[playerName];
        
        _logOutput->append(QString("Setting up player: %1 (External: %2)").arg(playerName).arg(isExternalPlayer ? "Yes" : "No"));
        
        if (isExternalPlayer) {
            
            if (!_playerExecutables.contains(playerName)) {
                _logOutput->append("Error: No executable found for player: " + playerName);
                continue;
            }
            
            playerId = _bloqusWidget->addExternalPlayer(
                playerName, 
                BloqusWidget::ALLOWED_TIME_5_MINUTES
            );
            
            if (playerId == Bloqus::Game::Player_Id::No_Player) {
                _logOutput->append("Failed to add player to game: " + playerName);
                continue;
            }
            
            QString executablePath = _playerExecutables[playerName];
            QFileInfo fileInfo(executablePath);
            
            if (!fileInfo.exists()) {
                _logOutput->append("Error: Executable does not exist: " + executablePath);
                continue;
            }
            
            if (!fileInfo.isExecutable()) {
                _logOutput->append("Error: File is not executable: " + executablePath);
                continue;
            }
            
            QProcess* process = new QProcess(this);
            process->setProperty("playerName", QVariant(playerName));
            
            process->setWorkingDirectory(fileInfo.dir().absolutePath());
            QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
            process->setProcessEnvironment(env);
            
            connect(process, &QProcess::readyReadStandardOutput, this, &ArenaManager::onExternalPlayerMoveReceived);
            connect(process, &QProcess::readyReadStandardError, this, &ArenaManager::onExternalPlayerDebugMessageReceived);
            
            _externalPlayerProcesses[playerId] = process;
            _playerNeedsInitialData[playerId] = true;
            
            _logOutput->append("Starting player process: " + playerName + " (" + executablePath + ")");
            process->start(executablePath, QStringList());
            
            if (!process->waitForStarted(2000)) {
                _logOutput->append("Failed to start player process: " + playerName);
                _logOutput->append("Error: " + process->errorString());
                continue;
            }
            
            _logOutput->append("Successfully started player process: " + playerName);
        } else {
            playerId = _bloqusWidget->addComputerPlayer(playerName, BloqusWidget::ALLOWED_TIME_5_MINUTES);
            
            if (playerId == Bloqus::Game::Player_Id::No_Player) {
                _logOutput->append("Failed to add AI player to game: " + playerName);
                continue;
            }
            
            _logOutput->append("Added AI player: " + playerName);
        }
    }
    
    if (_bloqusWidget->getNumberOfPlayers() == 0) {
        _logOutput->append("Error: No players could be added to the game.");
        return;
    }
    
    connect(_bloqusWidget, &BloqusWidget::currentPlayerChanged, this, &ArenaManager::onExternalPlayerMoveRequested);
    
    _bloqusWidget->startGame();
    _logOutput->append("Game started!");
}

QString ArenaManager::playerNoLastMove() const
{
    return QString("-1 -1 -1 -1 -1");
}

void ArenaManager::onStopMatchButtonClicked() {
    qDebug() << "Arrêt du match demandé...";
    
    _logOutput->clear();
    
    if (!_tournamentMode && _addPlayerBtn) {
    _addPlayerBtn->setEnabled(true);
        _addAIBtn->setEnabled(true);
    }

    if (!_bloqusWidget) {
        qDebug() << "   _bloqusWidget est NULL, impossible d'arrêter le match.";
        return;
    }

    disconnect(_bloqusWidget, &BloqusWidget::gameEnds, this, &ArenaManager::onGameEnded);
    disconnect(_bloqusWidget, &BloqusWidget::currentPlayerChanged, this, &ArenaManager::onExternalPlayerMoveRequested);
    disconnect(_bloqusWidget, &BloqusWidget::playerActionRejected, this, &ArenaManager::onPlayerActionRejected);
    disconnect(_bloqusWidget, &BloqusWidget::playerMoveRejected, this, &ArenaManager::onPlayerMoveRejected);

    _bloqusWidget->stopGame();
    qDebug() << "   Le jeu a été arrêté.";

    for (QProcess *process : _externalPlayerProcesses) {
        if (process) {
            process->kill();
            if (process->state() != QProcess::NotRunning) {
                process->waitForFinished(1000);
            }
            delete process;  
        }
    }
    _externalPlayerProcesses.clear();
    _playerNeedsInitialData.clear();
    qDebug() << "   Tous les processus des joueurs externes ont été supprimés.";

    if (!_tournamentMode) {
    _playerList->clear();
    _playerExecutables.clear();
        _playerTypes.clear();
    qDebug() << "   Liste des joueurs réinitialisée.";
    }

    cleanupBloqusWidget(_bloqusWidget);
    delete _bloqusWidget;
    _bloqusWidget = new BloqusWidget();
    _bloqusWidget->displayWaitingBoard(4);

    _mainLayout->addWidget(_bloqusWidget, 3);
    qDebug() << "   Plateau de jeu réinitialisé.";

    connect(_bloqusWidget, &BloqusWidget::gameEnds, this, &ArenaManager::onGameEnded);
    connect(_bloqusWidget, &BloqusWidget::playerActionRejected, this, &ArenaManager::onPlayerActionRejected);
    connect(_bloqusWidget, &BloqusWidget::playerMoveRejected, this, &ArenaManager::onPlayerMoveRejected);

    _logOutput->append("Match stopped and game reset successfully.");
    QMessageBox::information(this, "Match Stopped", "Le match a été arrêté et le jeu a été réinitialisé.");
}

void ArenaManager::onGameEnded() {
    _logOutput->append("Game ended!");
    
    if (_tournamentMode) {
        for (auto it = _externalPlayerProcesses.begin(); it != _externalPlayerProcesses.end(); ++it) {
            Bloqus::Game::Player_Id playerId = it.key();
            Bloqus::Game::Player* player = _bloqusWidget->getPlayer(playerId);
            
            if (player) {
                QString playerName = it.value()->property("playerName").toString();
                int score = player->points();
                _scores[playerName] = score;
                
                _logOutput->append(QString("Player %1 score: %2").arg(playerName).arg(score));
            }
        }
        
        _matchDone = true;
        emit matchCompleted();
    } else {
        QString scoreMessage = "Game finished!\n\nScores:\n";
        QMap<QString, int> playerScores; // To store scores for sorting
        
        int playerCount = _bloqusWidget->getNumberOfPlayers();
        _logOutput->append(QString("Total players: %1").arg(playerCount));
        
        for (int i = 0; i < 4; i++) { 
            Bloqus::Game::Player_Id playerId = static_cast<Bloqus::Game::Player_Id>(i);
            
            Bloqus::Game::Player* player = _bloqusWidget->getPlayer(playerId);
            if (player) {
                QString playerName;
                
                if (_externalPlayerProcesses.contains(playerId)) {
                    playerName = _externalPlayerProcesses[playerId]->property("playerName").toString();
                } else {
                    playerName = player->nickname();
                }
                
                int score = player->points();
                playerScores[playerName] = score;
                
                _logOutput->append(QString("Player %1 (ID:%2) score: %3").arg(playerName).arg(i).arg(score));
            }
        }
        
        for (auto it = playerScores.begin(); it != playerScores.end(); ++it) {
            scoreMessage += it.key() + ": " + QString::number(it.value()) + "\n";
        }
        
        if (playerScores.isEmpty()) {
            scoreMessage += "No player scores available.";
        }
        
        QMessageBox::information(this, "Game Results", scoreMessage);
    }
    
    for (auto it = _externalPlayerProcesses.begin(); it != _externalPlayerProcesses.end(); ++it) {
        QProcess* process = it.value();
        if (process && process->state() == QProcess::Running) {
            process->terminate();
            process->waitForFinished(500);
        }
    }
    
    _externalPlayerProcesses.clear();
    _playerNeedsInitialData.clear();
}

void ArenaManager::cleanupBloqusWidget(BloqusWidget* widget) {
    if (!widget) {
        return;
    }
    
    widget->disconnect();
    
    try {
        widget->stopGame();
        QCoreApplication::processEvents();
    } catch (...) {
        qDebug() << "Exception while cleaning up BloqusWidget resources";
    }

    widget->hide();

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
    Bloqus::Game::Player* player = _bloqusWidget->getPlayer(playerId);
    
    if (!player || !player->isExternal()) {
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

    QString playerName = process->property("playerName").toString();

    Bloqus::Game::Player_Id playerId = _externalPlayerProcesses.keys(process)[0];
    if (playerId == Bloqus::Game::Player_Id::No_Player) {
        qDebug() << "Error: Invalid Player ID: " << playerId;
        return;
    }

    QString response = process->readLine().trimmed();
    qDebug() << "Received response from player " << playerName << " (ID:" << playerId << "): " << response;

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

void ArenaManager::closeEvent(QCloseEvent *event) {
    qDebug() << "ArenaManager is closing, stopping all games and processes...";
    
    for (auto it = _externalPlayerProcesses.begin(); it != _externalPlayerProcesses.end(); ++it) {
        QProcess* process = it.value();
        if (process) {
            process->kill();
            if (process->state() != QProcess::NotRunning) {
                process->waitForFinished(1000);
            }
            delete process;
        }
    }
    _externalPlayerProcesses.clear();
    _playerNeedsInitialData.clear();
    
    if (_bloqusWidget) {
        cleanupBloqusWidget(_bloqusWidget);
    }
    
    if (_tournamentMode) {
        _matchDone = true;
        emit matchCompleted();
    }
    
    event->accept();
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
