/**
* @file mainwindow.h
 * @brief Header for the main window GUI class
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "structs.h"
#include "createStructs.h"
#include "paging_strategy.h"
#include "mmu.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

/**
 * @brief Main GUI Window Class
 * * Handles user inputs and displays simulation results
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief Constructor for MainWindow
     * @param parent Pointer to parent widget
     */
    MainWindow(QWidget *parent = nullptr);

    /**
     * @brief Destructor for MainWindow
     */
    ~MainWindow();

    // All "slots" (functions triggered by buttons) go here
private slots:
    /**
     * @brief Triggered when the Start button is clicked
     */
    void on_btnStart_clicked();

private:
    Ui::MainWindow *ui;

    // This is the simulation logic we moved from main.cpp
    int run_gui_simulation(ed_209* bot, paging_strategy* strategy, unsigned int* trace, int trace_length);
    void addResultToTable(QString strategyName, int faults, int accesses, unsigned long ticks);
};

#endif // MAINWINDOW_H
