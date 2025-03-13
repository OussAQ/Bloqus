#include "ScoreboardWidget.h"

#include <QHeaderView>
#include <QSortFilterProxyModel>
#include <QStandardItemModel>
#include <QString>
#include <QTableView>
#include <QVBoxLayout>

using namespace std;

ScoreboardWidget::ScoreboardWidget(Tournament* tournament, QWidget* parent)
    : QWidget(parent), _tournament(tournament), _table(new QTableWidget(tournament->players()->size(), 2)) {
    _table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    update();

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(_table);
}

void ScoreboardWidget::update() {
    _table->hide();
    _table->clear();

    QStringList headers = {"Players", "Scores"};
    _table->setHorizontalHeaderLabels(headers);

    for (size_t i = 0; i < _tournament->players()->size(); ++i) {
        _table->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(_tournament->players()->at(i)->getName())));

        // Ensure the score is stored as a numeric value for proper sorting
        QTableWidgetItem* scoreItem = new QTableWidgetItem();
        scoreItem->setData(Qt::EditRole, _tournament->players()->at(i)->globalScore());
        _table->setItem(i, 1, scoreItem);
    }

    _table->setSortingEnabled(true);
    _table->sortItems(1, Qt::DescendingOrder);

    _table->show();
}
