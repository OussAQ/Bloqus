#ifndef POOL_WIDGET_H
#define POOL_WIDGET_H

#include <QString>
#include <QTableWidget>
#include <QWidget>

#include "Pool.h"

class PoolWidget : public QWidget {
    Q_OBJECT

   public:
    PoolWidget(Pool* p, QString name, QWidget* parent = nullptr);
    void update(Pool* p);

   private:
    Pool* _p;
    QTableWidget* _table;

    void updateView();
};

#endif
