/**
 * @file mainwindow.cpp
 * @brief Implementation of main window for GUI
 * * This class integrates the logic for the main window of the GUI and runs the simulation
 */
#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QString>
#include <stdlib.h>
#include <time.h>

extern "C" {
#include "structs.h"
#include "createStructs.h"
#include "paging_strategy.h"
#include "mmu.h"
}

/**
 * @brief Constructor for main window
 * @param Parent pointer on parent widget
 */
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    srand(time(NULL));
}

/**
 * @brief Destructor for main window.
 * Deletes UI and frees resources.
 */
MainWindow::~MainWindow() {
    delete ui;
}

/**
 * @brief Function to run primary loop once button is pressed
 * * Reads the simulationparameters from the gui and initialises the structs used to run the algorithms on
 */
void MainWindow::on_btnStart_clicked() {
    int physical_frames = ui->lePhysicalFrames->text().toInt();
    int tlb_size = ui->leTLBSize->text().toInt();
    int sim_steps = ui->leSimSteps->text().toInt();
    int max_unique_pages = ui->leMaxPages->text().toInt();
    int workload_type = ui->comboWorkload->currentIndex();
    unsigned int seed;
    if (ui->leSeed->text().isEmpty()) {
        seed = static_cast<unsigned int>(time(NULL));
    } else {
        seed = ui->leSeed->text().toUInt();
    }
    srand(seed);
    ui->lblResult->setText("Simulation running...");
    ui->tableResults->setRowCount(0); // Clear old results
    unsigned int* trace = (unsigned int*)malloc(sizeof(unsigned int) * sim_steps);
    for (int i = 0; i < sim_steps; i++) {
        unsigned int page;

        if (workload_type == 0) {
            page = (i % 1200);
        }
        else if (workload_type == 1) {
            if ((rand() % 100) < 80) {
                page = rand() % 200;
            } else {
                page = 200 + (rand() % (PAGE_COUNT - 200));
            }
        }
        else {
            page = rand() % PAGE_COUNT;
        }
        unsigned int addr = (page << OFFSET_BITS) | (rand() % 1024);
        // Read/Write Ratio: 30% of accesses are "Writes" (Set Bit 31)
        if ((rand() % 100) < 30) {
            addr |= (1u << 31);
        }

        trace[i] = addr;
    }
    ed_209 *bot = (ed_209*)malloc(sizeof(ed_209));
    bot->mmu_p = (mmu*)calloc(1, sizeof(mmu));
    bot->mmu_p->tlb_p = createTLB(tlb_size);
    bot->mmu_p->process_p = createProcess(1);
    bot->mmu_p->ram = createRAM(physical_frames);
    bot->mmu_p->fifo_pointer = 0;
    bot->mmu_p->tlb_pointer = 0;
    paging_strategy* strategies[] = {
        &strategy_fifo,
        &strategy_lru,
        &strategy_second_chance,
        &strategy_nru,
        &strategy_nfu,
        &strategy_aging
    };
    for (paging_strategy* s : strategies) {
        run_gui_simulation(bot, s, trace, sim_steps);
    }
    ui->lblResult->setText("Simulation Successful!");
    free(trace);
    freeED209(bot);
}


/**
 * @brief Runs the simulation logic and implements all necessary dependancies.
 * * @param bot Pointer for ed_209 Roboter/MMU-Struct.
 * @param strategy The strategies used for testing (e.g. FIFO, LRU).
 * @param trace Array of addresses (Memory Trace).
 * @param trace_length Amount of accesses.
 * @return int Amount of page faults.
 */
int MainWindow::run_gui_simulation(ed_209* bot, paging_strategy* strategy, unsigned int* trace, int trace_length) {
    int faults = 0;
    // Reset MMU and Memory state for the fresh run
    bot->mmu_p->global_clock = 0;
    bot->mmu_p->fifo_pointer = 0;
    bot->mmu_p->tlb_pointer = 0;
    // Clear RAM frames
    for(unsigned int i=0; i < bot->mmu_p->ram->max_frames; i++) {
        bot->mmu_p->ram->frames[i] = -1;
    }
    bot->mmu_p->ram->used_frames_count = 0;
    // Reset Page Table Entries
    for(int i=0; i < PAGE_COUNT; i++) {
        pageTableEntry* pte = bot->mmu_p->process_p->page_table->entries[i];
        pte->frame_attributes = 0;
        pte->nfu_counter = 0;
        pte->aging_byte = 0;
        pte->last_access_timestamp = 0;
    }
    flush_tlb(bot->mmu_p->tlb_p);
    strategy->init(bot->mmu_p);
    for(int i = 0; i < trace_length; i++) {
        access_memory(bot->mmu_p, trace[i], strategy, &faults);
        if (i > 0 && i % 100 == 0 && strategy->on_timer_tick != NULL) {
            strategy->on_timer_tick(bot->mmu_p);
        }
    }
    addResultToTable(QString(strategy->name), faults, trace_length, bot->mmu_p->global_clock);
    return faults;
}

/**
 * @brief Adds values to the table
 * * @param strategyName Name of the strategy.
 * @param faults Amount of page faults.
 * @param accesses Amount of accesses.
 * @param ticks Amount of ticks that passed (global clock).
 */
void MainWindow::addResultToTable(QString strategyName, int faults, int accesses, unsigned long ticks) {
    int row = ui->tableResults->rowCount();
    ui->tableResults->insertRow(row);

    double miss_rate = ((double)faults / accesses) * 100.0;

    ui->tableResults->setItem(row, 0, new QTableWidgetItem(strategyName));
    ui->tableResults->setItem(row, 1, new QTableWidgetItem(QString::number(accesses)));
    ui->tableResults->setItem(row, 2, new QTableWidgetItem(QString::number(faults)));
    ui->tableResults->setItem(row, 3, new QTableWidgetItem(QString::number(miss_rate, 'f', 2) + "%"));
    ui->tableResults->setItem(row, 4, new QTableWidgetItem(QString::number(ticks)));
}
