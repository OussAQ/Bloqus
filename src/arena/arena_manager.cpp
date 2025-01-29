#include "arena_manager.h"
#include <QMessageBox>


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
    rightLayout->addWidget(startMatchBtn);
}

// SLOT: Opens a file dialog to select a player executable
void ArenaManager::onAddPlayerButtonClicked() {
    QString filePath = QFileDialog::getOpenFileName(
        this,
        "Select Player Executable",
        QDir::homePath(),  // Default to home directory
        "All Files (*)"  // Allow all files since executables may have no extension
    );

    if (!filePath.isEmpty()) {
        QFileInfo fileInfo(filePath);
        
        // Ensure the selected file is executable
        if (fileInfo.isExecutable()) {
            playerList->addItem("✔ " + filePath);
            qDebug() << "Added player:" << filePath;
        } else {
            QMessageBox::warning(this, "Invalid File", "The selected file is not executable.");
            qDebug() << "Rejected file (not executable):" << filePath;
        }
    }
}
