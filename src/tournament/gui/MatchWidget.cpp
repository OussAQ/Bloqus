#include "MatchWidget.h"

#include <QHeaderView>
#include <QLabel>
#include <QVBoxLayout>

using namespace std;

MatchWidget::MatchWidget(Match* m, QString name, QWidget* parent)
    : QWidget(parent), _m(m), _table(new QTableWidget(_m->size(), 2)) {
    _table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    QStringList headers = {"Players", "Scores"};
    _table->setHorizontalHeaderLabels(headers);

    for (int i = 0; i < _m->size(); i++) {
        _table->setItem(i, 0, new QTableWidgetItem("Init Name"));
        _table->setItem(i, 1, new QTableWidgetItem("Init Score"));
    }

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

void MatchWidget::updateView() {
    for (int i = 0; i < _m->size(); i++) {
        Player* p = _m->player(i);
        _table->item(i, 0)->setText(QString::fromStdString(p->getName()));
        _table->item(i, 1)->setText(QString("%1").arg(_m->getScore(p)));
    }
}

void MatchWidget::update(Match* m) {
    _m = m;
    updateView();
}
