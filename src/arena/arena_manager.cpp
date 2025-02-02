#include "arena_manager.h"
#include <QMessageBox>
#include <QFileInfo>
#include <QDebug>
#include <QProcess>  // Include QProcess for external players
#include <algorithm>  // Include algorithm for sorting
#include <QFileDialog>  
#include <QDir>         
#include <QInputDialog>  
#include <QLineEdit>     

#include "bloqus_game_player.h"  


ArenaManager::ArenaManager(QWidget *parent) : QMainWindow(parent) {
    // Main central widget
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    // Main layout (horizontal)
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);

    // Left: Game display
    _bloqus_widget = new BloqusWidget();
    _bloqus_widget->displayWaitingBoard(4);
    mainLayout->addWidget(_bloqus_widget, 3);

    // Right: Player Selection + Logs
    QVBoxLayout *rightLayout = new QVBoxLayout();
    mainLayout->addLayout(rightLayout, 1);

    // Player selection
    QLabel *playerLabel = new QLabel("Player selection:");
    rightLayout->addWidget(playerLabel);

    playerList = new QListWidget();
    rightLayout->addWidget(playerList);

    QPushButton *addPlayerBtn = new QPushButton("Add Player");
    addPlayerBtn->setStyleSheet("background-color: red; color: white;");
    rightLayout->addWidget(addPlayerBtn);
    connect(addPlayerBtn, &QPushButton::clicked, this, &ArenaManager::onAddPlayerButtonClicked);

    // Log output
    QLabel *logLabel = new QLabel("Log output:");
    rightLayout->addWidget(logLabel);

    QTextEdit *logOutput = new QTextEdit();
    logOutput->setReadOnly(true);
    logOutput->setText("player1.exe did something...\nplayer1.exe did something...\n");
    rightLayout->addWidget(logOutput);

    // Start Match Button
    QPushButton *startMatchBtn = new QPushButton("Start Match");
    startMatchBtn->setStyleSheet("background-color: red; color: white; font-size: 16px;");
    rightLayout->addWidget(startMatchBtn);
    connect(startMatchBtn, &QPushButton::clicked, this, &ArenaManager::onStartMatchButtonClicked);

    // Stop Match Button
    QPushButton *stopMatchBtn = new QPushButton("Stop Match");
    stopMatchBtn->setStyleSheet("background-color: gray; color: white; font-size: 16px;");
    rightLayout->addWidget(stopMatchBtn);
    connect(stopMatchBtn, &QPushButton::clicked, this, &ArenaManager::onStopMatchButtonClicked);


    // Connect game end signal to a new slot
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



/*void ArenaManager::onAddPlayerButtonClicked() {
    QString filePath = QFileDialog::getOpenFileName(
        this,
        "Select Player Executable",
        QDir::homePath(),
        "All Files (*)"
    );

    if (!filePath.isEmpty()) {
        QFileInfo fileInfo(filePath);
        if (fileInfo.isExecutable()) {
            // Ask the user for a custom name
            bool ok;
            QString customName = QInputDialog::getText(
                this, "Enter Player Name", "Player Name:", QLineEdit::Normal, fileInfo.baseName(), &ok);

            if (ok && !customName.isEmpty()) {
                playerExecutables[customName] = filePath;
                playerList->addItem("✔ " + customName);
                qDebug() << "Added player:" << customName << " -> " << filePath;
            } else {
                QMessageBox::warning(this, "Invalid Name", "Player name cannot be empty.");
            }
        } else {
            QMessageBox::warning(this, "Invalid File", "The selected file is not executable.");
        }
    }
}*/

void ArenaManager::onStartMatchButtonClicked() {
    _bloqus_widget->newGame(4);
    
    int playerCount = playerList->count();
    if (playerCount < 2) {
        QMessageBox::warning(this, "Not Enough Players", "You need at least 2 players to start a game.");
        return;
    }

    for (int i = 0; i < playerCount; i++) {
        QString playerName = playerList->item(i)->text().mid(2);  // Remove "✔ " prefix

        if (playerExecutables.contains(playerName)) {
            Bloqus::Game::Player_Id playerId = _bloqus_widget->addExternalPlayer(playerName, BloqusWidget::ALLOWED_TIME_5_MINUTES);
            
            if (playerId != Bloqus::Game::Player_Id::No_Player) {
                QProcess *process = new QProcess(this);
                process->setProgram(playerExecutables[playerName]);
                process->setArguments({});  // Pass additional arguments if needed
                process->start();
                
                externalPlayerProcesses[playerId] = process;

                connect(process, &QProcess::readyRead, this, &ArenaManager::onExternalPlayerMoveReceived);

                qDebug() << "Started external player:" << playerName << " with ID:" << playerId;
            } else {
                qDebug() << "Failed to add external player:" << playerName;
            }
        } else {
            _bloqus_widget->addPlayer(playerName, BloqusWidget::ALLOWED_TIME_5_MINUTES);
            qDebug() << "Added AI player:" << playerName;
        }
    }

    _bloqus_widget->startGame();
}




/*void ArenaManager::onStartMatchButtonClicked() {
    _bloqus_widget->newGame(4);
    
    int playerCount = playerList->count();
    QList<QProcess*> playerProcesses;

    if (playerCount < 2) {
        qDebug() << "No players selected. Using only built-in AI players.";
        for (int i = 0; i < 4; ++i) {
            QString aiPlayerName = "AI_Player_" + QString::number(i + 1);
            _bloqus_widget->addPlayer(aiPlayerName, BloqusWidget::ALLOWED_TIME_5_MINUTES);
            qDebug() << "Added AI player:" << aiPlayerName;
        }
    } else {
        for (int i = 0; i < playerCount; i++) {
            QString playerName = playerList->item(i)->text().mid(2);

            if (playerExecutables.contains(playerName)) {
                // Start the external player process
                QProcess *process = new QProcess(this);
                process->start(playerExecutables[playerName]);

                if (!process->waitForStarted()) {
                    qDebug() << "Error: Failed to start external player:" << playerExecutables[playerName];
                    continue;
                }

                // Store the process in the map
                Bloqus::Game::Player_Id playerId = static_cast<Bloqus::Game::Player_Id>(
                    _bloqus_widget->addExternalPlayer(playerName, BloqusWidget::ALLOWED_TIME_5_MINUTES)
                );
                externalPlayerProcesses[playerId] = process;

                qDebug() << "Started external player:" << playerName << " at " << playerExecutables[playerName];

                // Ensure that we listen for moves from the external player
                connect(process, &QProcess::readyRead, this, &ArenaManager::onExternalPlayerMoveReceived);
            }
        }

    }

    for (auto process : playerProcesses) {
    connect(process, &QProcess::readyRead, this, &ArenaManager::onExternalPlayerMoveReceived);
    }

    _bloqus_widget->startGame();
}*/


void ArenaManager::onStopMatchButtonClicked() {
    if (_bloqus_widget) {
        qDebug() << "Stopping match...";
        
        if (_bloqus_widget) {
            _bloqus_widget->stopGame();
        } else {
            qDebug() << "Warning: _bloqus_widget is NULL when trying to stop the match!";
        }
    }

    // Kill all external players
    for (auto process : externalPlayerProcesses) {
        if (process) {
            process->kill();
            process->waitForFinished();
        }
    }
    externalPlayerProcesses.clear();

    QMessageBox::information(this, "Match Stopped", "The match has been stopped.");
}



void ArenaManager::onGameEnded() {
    qDebug() << "onGameEnded() triggered";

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

    // Sort scores in descending order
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
    if (!externalPlayerProcesses.contains(playerId)) {
        qDebug() << "Error: Move requested for non-existent external player!";
        return;
    }

    QProcess *process = externalPlayerProcesses[playerId];
    if (process) {
        QString moveRequest = "MOVE_REQUEST\n";
        process->write(moveRequest.toUtf8());
        process->waitForBytesWritten();  // Ensure data is sent
        qDebug() << "Sent MOVE_REQUEST to external player:" << process->program();
    }
}



/*void ArenaManager::onExternalPlayerMoveRequested(Bloqus::Game::Player_Id playerId) {
    if (!externalPlayerProcesses.contains(playerId)) {
        qDebug() << "Error: No external process found for Player ID" << playerId;
        return;
    }

    QProcess *process = externalPlayerProcesses[playerId];
    process->write("MAKE_MOVE\n");  // Send a command to the external process
}*/


void ArenaManager::onExternalPlayerMoveReceived() {
    QProcess *process = qobject_cast<QProcess*>(sender());
    if (!process) {
        qDebug() << "Error: Received move from NULL process!";
        return;
    }

    QString response = process->readLine().trimmed();
    if (response.isEmpty()) {
        qDebug() << "Error: Empty move response from external player!";
        return;
    }

    qDebug() << "External player response:" << response;

    QStringList moveData = response.split(" ");
    if (moveData.size() < 3) {
        qDebug() << "Invalid move format!";
        return;
    }

    bool ok1, ok2;
    int row = moveData[1].toInt(&ok1);
    int col = moveData[2].toInt(&ok2);

    if (!ok1 || !ok2) {
        qDebug() << "Invalid move coordinates!";
        return;
    }

    Bloqus::Game::Player_Id playerId = static_cast<Bloqus::Game::Player_Id>(moveData[0].toInt());
    if (playerId == Bloqus::Game::Player_Id::No_Player) {
        qDebug() << "Invalid Player ID!";
        return;
    }

    // ✅ Use the getter method to access _game
    Bloqus::Game::Game* gameInstance = _bloqus_widget->getGame();
    if (!gameInstance) {
        qDebug() << "Error: Game instance is NULL!";
        return;
    }

    // ✅ FIX: Correct way to check if grid() exists
    if (&gameInstance->grid() == nullptr) {
        qDebug() << "Error: Game grid is NULL!";
        return;
    }

    qDebug() << "Applying move for Player ID:" << playerId << " at (" << row << "," << col << ")";
    _bloqus_widget->playerPlayMove(playerId, Bloqus::Game::Tetra_O, row, col);
}





/*void ArenaManager::onExternalPlayerMoveReceived() {
    QProcess *process = qobject_cast<QProcess *>(sender());
    if (!process) {
        qDebug() << "Error: Process not found!";
        return;
    }

    QString moveData = process->readAllStandardOutput().trimmed();
    qDebug() << "Received move from external player: " << moveData;

    QStringList moveParts = moveData.split(" ");
    if (moveParts.size() != 3) {
        qDebug() << "Error: Invalid move format!";
        return;
    }

    bool ok1, ok2;
    int piece = moveParts[0].toInt(&ok1);
    int row = moveParts[1].toInt(&ok2);
    int col = moveParts[2].toInt(&ok2);

    if (!ok1 || !ok2) {
        qDebug() << "Error: Failed to parse move!";
        return;
    }

    Bloqus::Game::Player_Id playerId;
    for (auto it = externalPlayerProcesses.begin(); it != externalPlayerProcesses.end(); ++it) {
        if (it.value() == process) {
            playerId = it.key();
            break;
        }
    }

    if (playerId == Bloqus::Game::Player_Id::No_Player) {
        qDebug() << "Error: Could not find player ID for process!";
        return;
    }

    qDebug() << "Applying move for player " << playerId << ": piece " << piece << " at " << row << "," << col;
    _bloqus_widget->playerPlayMove(playerId, static_cast<Bloqus::Game::Piece_Shape>(piece), row, col);
}*/
