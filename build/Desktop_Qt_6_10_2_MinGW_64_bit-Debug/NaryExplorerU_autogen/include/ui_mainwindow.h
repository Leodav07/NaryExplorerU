/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtGui/QAction>
#include <QtGui/QIcon>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionpaste;
    QAction *actioncopy;
    QAction *actioncut;
    QWidget *centralwidget;
    QVBoxLayout *verticalLayout_6;
    QVBoxLayout *verticalLayout;
    QVBoxLayout *verticalLayout_3;
    QHBoxLayout *horizontalLayout_2;
    QPushButton *goToHome;
    QPushButton *goToFatherButton_2;
    QPushButton *backButton;
    QPushButton *ForwardButton;
    QLineEdit *pathLineTool;
    QLineEdit *searchLine;
    QPushButton *searchButton;
    QHBoxLayout *horizontalLayout_5;
    QWidget *widget_13;
    QWidget *widget_14;
    QWidget *widget_15;
    QWidget *widget_16;
    QWidget *widget_17;
    QWidget *widget_18;
    QPushButton *listModeButton;
    QPushButton *iconlistButton;
    QPushButton *bigiconButton;
    QWidget *widget_19;
    QWidget *widget_20;
    QWidget *widget_21;
    QWidget *widget_22;
    QWidget *widget_23;
    QWidget *widget_24;
    QHBoxLayout *horizontalLayout_6;
    QVBoxLayout *verticalLayout_2;
    QLabel *labelFav;
    QListWidget *favoriteList;
    QHBoxLayout *horizontalLayout;
    QPushButton *recycleButton;
    QLabel *label;
    QListWidget *listWidget;
    QVBoxLayout *verticalLayout_5;
    QLabel *iconlabel;
    QPlainTextEdit *plainTextEdit_2;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(974, 590);
        actionpaste = new QAction(MainWindow);
        actionpaste->setObjectName("actionpaste");
        actionpaste->setMenuRole(QAction::MenuRole::NoRole);
        actioncopy = new QAction(MainWindow);
        actioncopy->setObjectName("actioncopy");
        actioncopy->setMenuRole(QAction::MenuRole::NoRole);
        actioncut = new QAction(MainWindow);
        actioncut->setObjectName("actioncut");
        actioncut->setMenuRole(QAction::MenuRole::NoRole);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        verticalLayout_6 = new QVBoxLayout(centralwidget);
        verticalLayout_6->setObjectName("verticalLayout_6");
        verticalLayout = new QVBoxLayout();
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout_3 = new QVBoxLayout();
        verticalLayout_3->setObjectName("verticalLayout_3");
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setObjectName("horizontalLayout_2");
        goToHome = new QPushButton(centralwidget);
        goToHome->setObjectName("goToHome");
        QIcon icon(QIcon::fromTheme(QIcon::ThemeIcon::GoHome));
        goToHome->setIcon(icon);

        horizontalLayout_2->addWidget(goToHome);

        goToFatherButton_2 = new QPushButton(centralwidget);
        goToFatherButton_2->setObjectName("goToFatherButton_2");
        QIcon icon1(QIcon::fromTheme(QIcon::ThemeIcon::GoUp));
        goToFatherButton_2->setIcon(icon1);

        horizontalLayout_2->addWidget(goToFatherButton_2);

        backButton = new QPushButton(centralwidget);
        backButton->setObjectName("backButton");
        QIcon icon2(QIcon::fromTheme(QIcon::ThemeIcon::GoPrevious));
        backButton->setIcon(icon2);

        horizontalLayout_2->addWidget(backButton);

        ForwardButton = new QPushButton(centralwidget);
        ForwardButton->setObjectName("ForwardButton");
        QIcon icon3(QIcon::fromTheme(QIcon::ThemeIcon::GoNext));
        ForwardButton->setIcon(icon3);

        horizontalLayout_2->addWidget(ForwardButton);

        pathLineTool = new QLineEdit(centralwidget);
        pathLineTool->setObjectName("pathLineTool");
        pathLineTool->setEnabled(true);
        pathLineTool->setReadOnly(true);

        horizontalLayout_2->addWidget(pathLineTool);

        searchLine = new QLineEdit(centralwidget);
        searchLine->setObjectName("searchLine");

        horizontalLayout_2->addWidget(searchLine);

        searchButton = new QPushButton(centralwidget);
        searchButton->setObjectName("searchButton");
        QIcon icon4(QIcon::fromTheme(QIcon::ThemeIcon::MailSend));
        searchButton->setIcon(icon4);

        horizontalLayout_2->addWidget(searchButton);

        horizontalLayout_2->setStretch(4, 2);
        horizontalLayout_2->setStretch(5, 1);

        verticalLayout_3->addLayout(horizontalLayout_2);


        verticalLayout->addLayout(verticalLayout_3);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setObjectName("horizontalLayout_5");
        widget_13 = new QWidget(centralwidget);
        widget_13->setObjectName("widget_13");

        horizontalLayout_5->addWidget(widget_13);

        widget_14 = new QWidget(centralwidget);
        widget_14->setObjectName("widget_14");

        horizontalLayout_5->addWidget(widget_14);

        widget_15 = new QWidget(centralwidget);
        widget_15->setObjectName("widget_15");

        horizontalLayout_5->addWidget(widget_15);

        widget_16 = new QWidget(centralwidget);
        widget_16->setObjectName("widget_16");

        horizontalLayout_5->addWidget(widget_16);

        widget_17 = new QWidget(centralwidget);
        widget_17->setObjectName("widget_17");

        horizontalLayout_5->addWidget(widget_17);

        widget_18 = new QWidget(centralwidget);
        widget_18->setObjectName("widget_18");

        horizontalLayout_5->addWidget(widget_18);

        listModeButton = new QPushButton(centralwidget);
        listModeButton->setObjectName("listModeButton");
        QIcon icon5(QIcon::fromTheme(QIcon::ThemeIcon::FormatJustifyCenter));
        listModeButton->setIcon(icon5);

        horizontalLayout_5->addWidget(listModeButton);

        iconlistButton = new QPushButton(centralwidget);
        iconlistButton->setObjectName("iconlistButton");
        QIcon icon6(QIcon::fromTheme(QIcon::ThemeIcon::EditSelectAll));
        iconlistButton->setIcon(icon6);

        horizontalLayout_5->addWidget(iconlistButton);

        bigiconButton = new QPushButton(centralwidget);
        bigiconButton->setObjectName("bigiconButton");
        QIcon icon7(QIcon::fromTheme(QIcon::ThemeIcon::MediaPlaybackStop));
        bigiconButton->setIcon(icon7);

        horizontalLayout_5->addWidget(bigiconButton);

        widget_19 = new QWidget(centralwidget);
        widget_19->setObjectName("widget_19");

        horizontalLayout_5->addWidget(widget_19);

        widget_20 = new QWidget(centralwidget);
        widget_20->setObjectName("widget_20");

        horizontalLayout_5->addWidget(widget_20);

        widget_21 = new QWidget(centralwidget);
        widget_21->setObjectName("widget_21");

        horizontalLayout_5->addWidget(widget_21);

        widget_22 = new QWidget(centralwidget);
        widget_22->setObjectName("widget_22");

        horizontalLayout_5->addWidget(widget_22);

        widget_23 = new QWidget(centralwidget);
        widget_23->setObjectName("widget_23");

        horizontalLayout_5->addWidget(widget_23);

        widget_24 = new QWidget(centralwidget);
        widget_24->setObjectName("widget_24");

        horizontalLayout_5->addWidget(widget_24);


        verticalLayout->addLayout(horizontalLayout_5);

        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setObjectName("horizontalLayout_6");
        verticalLayout_2 = new QVBoxLayout();
        verticalLayout_2->setObjectName("verticalLayout_2");
        labelFav = new QLabel(centralwidget);
        labelFav->setObjectName("labelFav");
        QFont font;
        font.setFamilies({QString::fromUtf8("Microsoft PhagsPa")});
        font.setPointSize(16);
        font.setBold(true);
        labelFav->setFont(font);
        labelFav->setTextFormat(Qt::TextFormat::AutoText);
        labelFav->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_2->addWidget(labelFav);

        favoriteList = new QListWidget(centralwidget);
        favoriteList->setObjectName("favoriteList");

        verticalLayout_2->addWidget(favoriteList);

        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setObjectName("horizontalLayout");
        recycleButton = new QPushButton(centralwidget);
        recycleButton->setObjectName("recycleButton");
        QIcon icon8(QIcon::fromTheme(QIcon::ThemeIcon::EditDelete));
        recycleButton->setIcon(icon8);

        horizontalLayout->addWidget(recycleButton);

        label = new QLabel(centralwidget);
        label->setObjectName("label");
        QFont font1;
        font1.setFamilies({QString::fromUtf8("Microsoft PhagsPa")});
        font1.setPointSize(12);
        font1.setBold(true);
        label->setFont(font1);

        horizontalLayout->addWidget(label);


        verticalLayout_2->addLayout(horizontalLayout);


        horizontalLayout_6->addLayout(verticalLayout_2);

        listWidget = new QListWidget(centralwidget);
        listWidget->setObjectName("listWidget");
        listWidget->setEnabled(true);
        listWidget->setMinimumSize(QSize(0, 0));
        listWidget->setSizeIncrement(QSize(0, 0));
        listWidget->setBaseSize(QSize(0, 0));
        listWidget->setAutoFillBackground(false);
        listWidget->setFrameShape(QFrame::Shape::VLine);
        listWidget->setProperty("showDropIndicator", QVariant(true));
        listWidget->setDragEnabled(true);
        listWidget->setDragDropMode(QAbstractItemView::DragDropMode::DragDrop);
        listWidget->setResizeMode(QListView::ResizeMode::Fixed);
        listWidget->setLayoutMode(QListView::LayoutMode::SinglePass);
        listWidget->setSpacing(0);
        listWidget->setGridSize(QSize(0, 0));

        horizontalLayout_6->addWidget(listWidget);

        verticalLayout_5 = new QVBoxLayout();
        verticalLayout_5->setObjectName("verticalLayout_5");
        iconlabel = new QLabel(centralwidget);
        iconlabel->setObjectName("iconlabel");
        iconlabel->setAlignment(Qt::AlignmentFlag::AlignCenter);

        verticalLayout_5->addWidget(iconlabel);

        plainTextEdit_2 = new QPlainTextEdit(centralwidget);
        plainTextEdit_2->setObjectName("plainTextEdit_2");
        QFont font2;
        font2.setFamilies({QString::fromUtf8("Microsoft PhagsPa")});
        font2.setPointSize(11);
        plainTextEdit_2->setFont(font2);
        plainTextEdit_2->setReadOnly(true);

        verticalLayout_5->addWidget(plainTextEdit_2);

        verticalLayout_5->setStretch(0, 1);
        verticalLayout_5->setStretch(1, 2);

        horizontalLayout_6->addLayout(verticalLayout_5);

        horizontalLayout_6->setStretch(0, 2);
        horizontalLayout_6->setStretch(1, 5);
        horizontalLayout_6->setStretch(2, 3);

        verticalLayout->addLayout(horizontalLayout_6);


        verticalLayout_6->addLayout(verticalLayout);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        listWidget->setCurrentRow(-1);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        actionpaste->setText(QCoreApplication::translate("MainWindow", "paste", nullptr));
#if QT_CONFIG(shortcut)
        actionpaste->setShortcut(QCoreApplication::translate("MainWindow", "Ctrl+V", nullptr));
#endif // QT_CONFIG(shortcut)
        actioncopy->setText(QCoreApplication::translate("MainWindow", "copy", nullptr));
#if QT_CONFIG(shortcut)
        actioncopy->setShortcut(QCoreApplication::translate("MainWindow", "Ctrl+C", nullptr));
#endif // QT_CONFIG(shortcut)
        actioncut->setText(QCoreApplication::translate("MainWindow", "cut", nullptr));
#if QT_CONFIG(shortcut)
        actioncut->setShortcut(QCoreApplication::translate("MainWindow", "Ctrl+X", nullptr));
#endif // QT_CONFIG(shortcut)
        goToHome->setText(QString());
        goToFatherButton_2->setText(QString());
        backButton->setText(QString());
        ForwardButton->setText(QString());
        searchButton->setText(QString());
        listModeButton->setText(QString());
        iconlistButton->setText(QString());
        bigiconButton->setText(QString());
        labelFav->setText(QCoreApplication::translate("MainWindow", "Favorites", nullptr));
        recycleButton->setText(QString());
        label->setText(QCoreApplication::translate("MainWindow", "Recycle Bin", nullptr));
        iconlabel->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
