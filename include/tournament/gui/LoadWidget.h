#ifndef LOAD_DIR_WIDGET_H
#define LOAD_DIR_WIDGET_H

#include <QFileDialog>
#include <QLabel>
#include <QListWidget>
#include <QStringList>
#include <QWidget>

class QLineEdit;

class LoadWidget : public QWidget {
    Q_OBJECT

   public:
    LoadWidget(QWidget* parent = nullptr);
    QStringList* getFileNames();
    std::vector<std::string> fileNameVector();
    bool validSelection();

   public slots:
    void openDir();

   signals:
    int confirm();

   private:
    QListWidget* _listView;
    QStringList* _fileList;
    QFileDialog _dialog;
    QLabel* _errorMsg;
    QPushButton* _confirm;
    bool _valid;

    void showErrorMsg(QString msg);
    void errorHandling();
};

#endif
