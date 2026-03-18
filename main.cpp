/**
* @file main.cpp
 * @brief Entry point for the application
 * * Starts the Qt application and displays the main window
 */

#include "mainwindow.h"

#include <QApplication>
#include <stdlib.h>
#include "structs.h"
#include "paging_strategy.h"

int access_memory(mmu* mmu_p, unsigned int virtual_addr, paging_strategy* strategy, int* fault_counter);

/**
 * @brief Main execution function
 * * Generates the main window used in the GUI and starts the event loop
 * @param argc Number of command line arguments
 * @param argv Array of command line arguments
 * @return int Exit status of the application
 */
int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
