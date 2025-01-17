/********************************************************************************
** Form generated from reading UI file 'game_window.ui'
**
** Created by: Qt User Interface Compiler version 5.15.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_GAME_WINDOW_H
#define UI_GAME_WINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QVBoxLayout>
#include "bloqus_gui_game_view.h"

QT_BEGIN_NAMESPACE

class Ui_Game_Window
{
public:
    QVBoxLayout *verticalLayout_2;
    QSplitter *splitter;
    Bloqus::Gui::Game_View *grid_view;

    void setupUi(QDialog *Game_Window)
    {
        if (Game_Window->objectName().isEmpty())
            Game_Window->setObjectName(QString::fromUtf8("Game_Window"));
        Game_Window->resize(400, 300);
        Game_Window->setWindowTitle(QString::fromUtf8("Bloqus"));
        verticalLayout_2 = new QVBoxLayout(Game_Window);
        verticalLayout_2->setSpacing(2);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(2, 2, 2, 2);
        splitter = new QSplitter(Game_Window);
        splitter->setObjectName(QString::fromUtf8("splitter"));
        splitter->setOrientation(Qt::Horizontal);
        splitter->setOpaqueResize(false);
        grid_view = new Bloqus::Gui::Game_View(splitter);
        grid_view->setObjectName(QString::fromUtf8("grid_view"));
        splitter->addWidget(grid_view);

        verticalLayout_2->addWidget(splitter);


        retranslateUi(Game_Window);

        QMetaObject::connectSlotsByName(Game_Window);
    } // setupUi

    void retranslateUi(QDialog *Game_Window)
    {
        (void)Game_Window;
    } // retranslateUi

};

namespace Ui {
    class Game_Window: public Ui_Game_Window {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_GAME_WINDOW_H
