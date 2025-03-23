#include "TournamentMainWidget.h"

#include "TabWidget.h"

using namespace std;

TournamentMainWidget::TournamentMainWidget(QWidget* parent) : QWidget(parent), _loadWidget(new LoadWidget()) {
    this->setWindowState(Qt::WindowMaximized);

    connect(_loadWidget, &LoadWidget::confirm, this, &TournamentMainWidget::switchWidget);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(_loadWidget, Qt::AlignCenter);
}

void TournamentMainWidget::switchWidget() {
    if (!_loadWidget->validSelection()) return;

    layout()->removeWidget(_loadWidget);
    _loadWidget->hide();
    TabWidget* tabs = new TabWidget(_loadWidget->fileNameVector());
    layout()->addWidget(tabs);
}