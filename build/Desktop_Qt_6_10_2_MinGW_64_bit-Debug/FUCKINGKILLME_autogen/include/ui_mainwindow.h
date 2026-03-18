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
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QGridLayout *gridLayout;
    QLabel *label_3;
    QLabel *lblResult;
    QLineEdit *leMaxPages;
    QTableWidget *tableResults;
    QLabel *label_4;
    QLabel *label;
    QLineEdit *lePhysicalFrames;
    QLineEdit *leTLBSize;
    QLineEdit *leSimSteps;
    QLabel *label_2;
    QPushButton *btnStart;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(630, 318);
        MainWindow->setStyleSheet(QString::fromUtf8("\n"
"QWidget {\n"
"    background-color: #1E1E1E;  \n"
"    color: #F0E0F6;            \n"
"    font-family: 'Segoe UI', sans-serif;\n"
"    font-size: 11pt;\n"
"}\n"
"\n"
"QLabel {\n"
"    font-family: 'Cascadia Code', monospace;\n"
"    font-size: 9pt;\n"
"    color: #D8BFD8;  /* Thistle (light magenta) */\n"
"}\n"
"\n"
"QPushButton {\n"
"    background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #6A0DAD, stop:1 #7B1FA2);\n"
"    color: #FFFFFF;\n"
"    border: 1px solid #8A2BE2; \n"
"    padding: 6px 12px;\n"
"    border-radius: 5px;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #7B1FA2, stop:1 #AB1FA2);  /* Medium purple */\n"
"    border: 1px solid #BA55D3;\n"
"}\n"
"\n"
"QLineEdit, QComboBox {\n"
"    background-color: #1E1E1E; \n"
"    color: #F0E0F6;\n"
"    border: 1px solid #8A2BE2;\n"
"    padding: 4px;\n"
"    border-radius: 4px;\n"
"}\n"
"\n"
"QListWidget {\n"
"    background-color: #1E1E1E;\n"
"    "
                        "color: #F0E0F6;\n"
"    border: 1px solid #8A2BE2;\n"
"}\n"
"\n"
"QDialog {\n"
"    background-color: #1E1E1E;\n"
"}\n"
"\n"
"QGroupBox {\n"
"    border: 1px solid #8A2BE2;\n"
"    margin-top: 10px;\n"
"    padding: 10px;\n"
"    border-radius: 4px;\n"
"}\n"
"\n"
"QGroupBox::title {\n"
"    subcontrol-origin: margin;\n"
"    subcontrol-position: top left;\n"
"    padding: 0 3px;\n"
"    color: #D8BFD8;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"\n"
"QComboBox QAbstractItemView {\n"
"    background-color: #1E1E1E; \n"
"    color: #F0E0F6;         \n"
"    selection-background-color: #8A2BE2;  \n"
"    selection-color: #FFFFFF;\n"
"    border: 1px solid #8A2BE2;\n"
"    outline: 0;\n"
"}\n"
"\n"
"/* Optional: simulate a sidebar effect with padding or border */\n"
"QComboBox QAbstractItemView::item:selected {\n"
"    border-left: 4px solid qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #7B1FA2, stop:1 #AB1FA2);  \n"
"    padding-left: 6px;\n"
"}\n"
"\n"
"\n"
"QComboBox:hover, QLineEdit:hover {\n"
"    border: 1px "
                        "solid #BA55D3;\n"
"}\n"
"\n"
"\n"
"QLineEdit:focus, QComboBox:focus {\n"
"    border: 2px solid #BA55D3;\n"
"    background-color: #2A2A2A;\n"
"}\n"
"\n"
"\n"
"QDialog, QGroupBox {\n"
"    border: 1px solid #8A2BE2;\n"
"    background-color: #1E1E1E;\n"
"    border-radius: 6px;\n"
"    padding: 10px;\n"
"}\n"
"\n"
"\n"
"QListWidget::item:selected {\n"
"    color: #FFFFFF;              \n"
"    border-left: 4px solid qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #7B1FA2, stop:1 #AB1FA2);;  \n"
"    padding-left: 6px;              \n"
"}\n"
"\n"
"\n"
"QListWidget::item:hover {\n"
"    background-color: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #7B1FA2, stop:1 #AB1FA2);;\n"
"    color: #FFFFFF;\n"
"}\n"
"\n"
"QToolTip {\n"
"    background-color: #2A2A2A;\n"
"    color: #F0E0F6;\n"
"    border: 1px solid #8A2BE2;\n"
"    padding: 5px;\n"
"    font-size: 10pt;\n"
"}\n"
"\n"
"QToolBar{\n"
"    color: #FFFFFF;\n"
"    border: 1px solid qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #6A0DAD, stop:1 #7B1FA2);\n"
""
                        "    padding: 6px 12px;\n"
"    border-radius: 10px;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"\n"
"QToolButton {\n"
"    font-size: 11pt;\n"
"    color: #D8BFD8;\n"
"    border: none;\n"
"    padding: 5px;\n"
"}\n"
"\n"
"QToolButton:hover {\n"
"    background-color: #2b2b2b;\n"
"    border-radius: 5px;\n"
"}\n"
""));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        gridLayout = new QGridLayout(centralwidget);
        gridLayout->setObjectName("gridLayout");
        label_3 = new QLabel(centralwidget);
        label_3->setObjectName("label_3");

        gridLayout->addWidget(label_3, 6, 0, 1, 3);

        lblResult = new QLabel(centralwidget);
        lblResult->setObjectName("lblResult");

        gridLayout->addWidget(lblResult, 9, 2, 1, 1);

        leMaxPages = new QLineEdit(centralwidget);
        leMaxPages->setObjectName("leMaxPages");

        gridLayout->addWidget(leMaxPages, 1, 0, 1, 3);

        tableResults = new QTableWidget(centralwidget);
        if (tableResults->columnCount() < 4)
            tableResults->setColumnCount(4);
        QTableWidgetItem *__qtablewidgetitem = new QTableWidgetItem();
        tableResults->setHorizontalHeaderItem(0, __qtablewidgetitem);
        QTableWidgetItem *__qtablewidgetitem1 = new QTableWidgetItem();
        tableResults->setHorizontalHeaderItem(1, __qtablewidgetitem1);
        QTableWidgetItem *__qtablewidgetitem2 = new QTableWidgetItem();
        tableResults->setHorizontalHeaderItem(2, __qtablewidgetitem2);
        QTableWidgetItem *__qtablewidgetitem3 = new QTableWidgetItem();
        tableResults->setHorizontalHeaderItem(3, __qtablewidgetitem3);
        tableResults->setObjectName("tableResults");
        tableResults->horizontalHeader()->setStretchLastSection(true);

        gridLayout->addWidget(tableResults, 1, 3, 7, 1);

        label_4 = new QLabel(centralwidget);
        label_4->setObjectName("label_4");

        gridLayout->addWidget(label_4, 4, 0, 1, 3);

        label = new QLabel(centralwidget);
        label->setObjectName("label");

        gridLayout->addWidget(label, 0, 0, 1, 3);

        lePhysicalFrames = new QLineEdit(centralwidget);
        lePhysicalFrames->setObjectName("lePhysicalFrames");

        gridLayout->addWidget(lePhysicalFrames, 3, 0, 1, 3);

        leTLBSize = new QLineEdit(centralwidget);
        leTLBSize->setObjectName("leTLBSize");

        gridLayout->addWidget(leTLBSize, 5, 0, 1, 3);

        leSimSteps = new QLineEdit(centralwidget);
        leSimSteps->setObjectName("leSimSteps");

        gridLayout->addWidget(leSimSteps, 7, 0, 1, 3);

        label_2 = new QLabel(centralwidget);
        label_2->setObjectName("label_2");

        gridLayout->addWidget(label_2, 2, 0, 1, 3);

        btnStart = new QPushButton(centralwidget);
        btnStart->setObjectName("btnStart");

        gridLayout->addWidget(btnStart, 9, 1, 1, 1);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 630, 26));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "Speicherzugriffe", nullptr));
        lblResult->setText(QCoreApplication::translate("MainWindow", "Not Yet run", nullptr));
        leMaxPages->setText(QCoreApplication::translate("MainWindow", "1200", nullptr));
        QTableWidgetItem *___qtablewidgetitem = tableResults->horizontalHeaderItem(0);
        ___qtablewidgetitem->setText(QCoreApplication::translate("MainWindow", "Strategy", nullptr));
        QTableWidgetItem *___qtablewidgetitem1 = tableResults->horizontalHeaderItem(1);
        ___qtablewidgetitem1->setText(QCoreApplication::translate("MainWindow", "Page Faults", nullptr));
        QTableWidgetItem *___qtablewidgetitem2 = tableResults->horizontalHeaderItem(2);
        ___qtablewidgetitem2->setText(QCoreApplication::translate("MainWindow", "Total Accesses", nullptr));
        QTableWidgetItem *___qtablewidgetitem3 = tableResults->horizontalHeaderItem(3);
        ___qtablewidgetitem3->setText(QCoreApplication::translate("MainWindow", "Simulated time", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "TLB-Gr\303\266\303\237e", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "Virtuelle Seiten", nullptr));
        lePhysicalFrames->setText(QCoreApplication::translate("MainWindow", "256", nullptr));
        leTLBSize->setText(QCoreApplication::translate("MainWindow", "16", nullptr));
        leSimSteps->setText(QCoreApplication::translate("MainWindow", "5000", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "Physische Frames", nullptr));
        btnStart->setText(QCoreApplication::translate("MainWindow", "Start", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
