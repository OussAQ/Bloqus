#include "PoolWidget.h"

#include <QFontMetrics>
#include <QHeaderView>
#include <QLabel>
#include <QVBoxLayout>

using namespace std;

PoolWidget::PoolWidget(Pool* p, QString name, QWidget* parent)
    : QWidget(parent), _p(p), _table(new QTableWidget(_p->size(), 1)) {
    _table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    updateView();

    int totalHeight = _table->verticalHeader()->length();
    totalHeight += _table->horizontalHeader()->height();
    totalHeight += _table->frameWidth() * 2;
    _table->setFixedHeight(totalHeight);
    _table->setSelectionMode(QAbstractItemView::NoSelection);

    QLabel* nameL = new QLabel(name);
    QFontMetrics metrics(nameL->font());
    int fontHeight = metrics.height();
    nameL->setFixedHeight(fontHeight);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(nameL, 0);
    layout->addWidget(_table, 0);

    layout->setAlignment(nameL, Qt::AlignTop);
    layout->setAlignment(_table, Qt::AlignTop);

    setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(10);

    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    adjustSize();
}

/*
PoolWidget::PoolWidget(Pool* p, QString name, QWidget* parent)
    : QWidget(parent), _p(p), _table(new QTableWidget(_p->size(), 1)) {
    _table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    updateView();

    // Calculate the exact height of the table
    int totalHeight = _table->verticalHeader()->length();
    totalHeight += _table->horizontalHeader()->height();
    totalHeight += _table->frameWidth() * 2;
    _table->setFixedHeight(totalHeight);

    QLabel* nameL = new QLabel(name);
    QFontMetrics metrics(nameL->font());
    int fontHeight = metrics.height();
    nameL->setFixedHeight(fontHeight);

    // Adjust layout margins and spacing
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(nameL, 0);
    layout->addWidget(_table, 0);

    layout->setContentsMargins(0, 0, 0, 0);  // Remove margins
    layout->setSpacing(0);                   // Remove spacing between widgets

    layout->setAlignment(Qt::AlignTop);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
    adjustSize();  // Adjust size to fit content
}
*/

void PoolWidget::updateView() {
    _table->hide();
    _table->clear();
    QStringList headers = {"Players"};
    _table->setHorizontalHeaderLabels(headers);
    for (int i = 0; i < _p->size(); i++) {
        QString name = QString::fromStdString(_p->player(i)->getName());
        _table->setItem(i, 0, new QTableWidgetItem(name));
    }
    _table->show();
}

void PoolWidget::update(Pool* p) {
    _p = p;
    updateView();
}
