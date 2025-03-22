#ifndef NUMBERDISPLAYWIDGET_H
#define NUMBERDISPLAYWIDGET_H

#include <QString>
#include <QWidget>

class QLabel;
class QHBoxLayout;

class NumberDisplayWidget : public QWidget {
    Q_OBJECT

   public:
    explicit NumberDisplayWidget(QString label, int currentNumber, int totalNumber, int fontSize,
                                 QWidget* parent = nullptr);

    void setAlignment(Qt::Alignment a);

   public slots:
    void update(int currentNumber, int totalNumber);

   private:
    QLabel* _wordLabel;
    QLabel* _currentLabel;
    QLabel* _slashLabel;
    QLabel* _totalLabel;
    QHBoxLayout* _layout;
    int _fontSize;
};

#endif  // NUMBERDISPLAYWIDGET_H
