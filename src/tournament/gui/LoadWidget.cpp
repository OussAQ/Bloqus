#include "LoadWidget.h"

#include <QPushButton>
#include <QVBoxLayout>
#include <QFileInfo>

using namespace std;

LoadWidget::LoadWidget(QWidget* parent)
    : QWidget(parent),
      _listView(new QListWidget()),
      _fileList(new QStringList()),
      _errorMsg(new QLabel("")),
      _valid(false) {
    // title
    QLabel* title = new QLabel("Please Select Player Directory");
    title->setStyleSheet("font-size: 20px;");
    title->setAlignment(Qt::AlignCenter);

    _errorMsg->setStyleSheet("font-size: 15px; color: red;");

    // select button
    QPushButton* select = new QPushButton("Select Player Directory");
    connect(select, &QPushButton::clicked, this, &LoadWidget::openDir);

    // confirm button
    _confirm = new QPushButton("Confirm");
    connect(_confirm, &QPushButton::clicked, this, &LoadWidget::confirm);
    _confirm->setEnabled(false);

    // dialog
    _dialog.setFileMode(QFileDialog::Directory);
    _dialog.setOptions(QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);
    _dialog.setViewMode(QFileDialog::List);

    // layout
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(title);
    layout->addWidget(_errorMsg);
    layout->addWidget(select);
    layout->addWidget(_listView);
    layout->addWidget(_confirm);
}

void LoadWidget::openDir() {
    _fileList->clear();
    _listView->clear();
    _errorMsg->setText("");

    if (!_dialog.exec()) return;

    QString dirPath = _dialog.selectedFiles().first();
    QDir dir(dirPath);
    QStringList files = dir.entryList(QDir::Files);

    for (auto filename : files) {
        // Store the full absolute path to the file
        QString fullPath = dir.absoluteFilePath(filename);
        QFileInfo fileInfo(fullPath);
        
        if (fileInfo.isExecutable()) {
            _fileList->append(fullPath);
            // Display just the filename in the list view for clarity
            _listView->addItem(filename);
        }
    }
/*
    QDir dir(_dialog.selectedFiles().first());
    QStringList files = dir.entryList(QDir::Files);

    for (auto filename : files) {
        _fileList->append(filename);
    }
    _listView->addItems(*_fileList);*/

    errorHandling();
}

void LoadWidget::errorHandling() {
    if (_fileList->empty()) {
        showErrorMsg("No files in directory");
    } else if (_fileList->size() != 32) {
        showErrorMsg("32 player files required");
    } else {
        _valid = true;
        _confirm->setEnabled(true);
    }
}

QStringList* LoadWidget::getFileNames() { return _fileList; }

std::vector<std::string> LoadWidget::fileNameVector() {
    std::vector<std::string> result;
    for (auto path : *_fileList) {
        result.push_back(path.toStdString());
    }
    return result;
}

void LoadWidget::showErrorMsg(QString msg) {
    _errorMsg->setText(msg);
    _valid = false;
    _confirm->setEnabled(false);
}

bool LoadWidget::validSelection() { return _valid; }