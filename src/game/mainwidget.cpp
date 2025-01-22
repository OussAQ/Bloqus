#include "mainwidget.h"
#include "bloqus_widget.h"

#include <QWidget>
#include <QObject>

MainWidget::MainWidget(QWidget *parent) : QWidget(parent)
{
    setGeometry(100, 100, 1500, 800);
    setWindowTitle("Bloqus Arena");
}

void MainWidget::createBloqus()
{
    _bloqus_widget = new Bloqus::Gui::BloqusWidget(this);
    _bloqus_widget->setGeometry(0, 0, 500, 500);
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
