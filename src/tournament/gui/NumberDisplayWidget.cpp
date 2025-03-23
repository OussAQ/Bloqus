#include "NumberDisplayWidget.h"

#include <QFont>
#include <QFontMetrics>
#include <QHBoxLayout>
#include <QLabel>

using namespace std;

void setContentSize(QLabel* label) {
    QFontMetrics metrics(label->font());
    int width = metrics.horizontalAdvance(label->text());
    int height = metrics.height();
    label->setFixedSize(width, height);
}

NumberDisplayWidget::NumberDisplayWidget(QString label, int currentNumber, int totalNumber, int fontSize,
                                         QWidget* parent)
    : QWidget(parent), _fontSize(fontSize) {
    // create labels
    _wordLabel = new QLabel(label, this);
    _currentLabel = new QLabel(QString::number(currentNumber), this);
    _slashLabel = new QLabel("/", this);
    _totalLabel = new QLabel(QString::number(totalNumber), this);

    // fonts
    QFont font = _wordLabel->font();
    font.setPointSize(fontSize);

    QFont fontSmall = _wordLabel->font();
    float small = fontSize * 0.7;
    fontSmall.setPointSize(small);

    QFont fontMedium = _wordLabel->font();
    float medium = fontSize * 0.9;
    fontMedium.setPointSize(medium);

    // set font size
    _wordLabel->setFont(fontMedium);
    _currentLabel->setFont(font);
    _slashLabel->setFont(fontSmall);
    _totalLabel->setFont(fontSmall);

    setContentSize(_wordLabel);
    setContentSize(_currentLabel);
    setContentSize(_slashLabel);
    setContentSize(_totalLabel);

    // add to layout
    _layout = new QHBoxLayout(this);
    _layout->addWidget(_wordLabel, 0);
    _layout->addWidget(_currentLabel, 0);
    _layout->addWidget(_slashLabel, 0);
    _layout->addWidget(_totalLabel, 0);

    _layout->setSpacing(0);
    _layout->setContentsMargins(0, 0, 0, 0);
    _layout->setAlignment(Qt::AlignLeft);
}

void NumberDisplayWidget::setAlignment(Qt::Alignment a) { _layout->setAlignment(a); }

void NumberDisplayWidget::update(int currentNumber, int totalNumber) {
    _currentLabel->setText(QString::number(currentNumber));
    _totalLabel->setText(QString::number(totalNumber));
}
