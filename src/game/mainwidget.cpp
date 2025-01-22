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
}

void MainWidget::createBloqus()
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    QVBoxLayout *vBox = new QVBoxLayout(centralWidget);

    _bloqus_widget = new Bloqus::Gui::BloqusWidget();
    vBox->addWidget(_bloqus_widget);

    connect(_bloqus_widget, SIGNAL(errorMessage(QString)), this, SLOT(onError(QString)));

    _bloqus_widget->newGame(4);
    _bloqus_widget->addPlayer("Alain", Bloqus::Gui::BloqusWidget::ALLOWED_TIME_5_MINUTES);
    _bloqus_widget->addPlayer("Karim", Bloqus::Gui::BloqusWidget::ALLOWED_TIME_5_MINUTES);
    _bloqus_widget->addPlayer("Régis", Bloqus::Gui::BloqusWidget::ALLOWED_TIME_5_MINUTES);
    _bloqus_widget->addPlayer("Hélène", Bloqus::Gui::BloqusWidget::ALLOWED_TIME_5_MINUTES);
    _bloqus_widget->startGame();
}

void MainWidget::onError(QString message) {
    qDebug() << message;
}
