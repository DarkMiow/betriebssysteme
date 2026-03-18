/**
* @file structs.h
 * @brief Definition of core data structures for the MMU simulation
 */

#ifndef STRUCT_HEADER
#define STRUCT_HEADER
#include <stdlib.h>
#include "systemParameters.h"

// Frame Attribute Flags
#define FLAG_PRESENT     0b00000001
#define FLAG_REFERENCED  0b00000010 // R-Bit
#define FLAG_MODIFIED    0b00000100 // M-Bit
#define FLAG_TLB         0b10000000

// Forward Declaration
struct s_mmu;

/**
 * @brief Page Table Entry Structure
 * * Contains physical mapping and metadata for replacement algorithms
 */
typedef struct s_pageTableEntry {
    unsigned int page_frame_index;
    unsigned char frame_attributes;

    // Simulation data
    unsigned long last_access_timestamp; // Used for LRU
    unsigned long entry_time;            // Used for FIFO

    // New variables for NFU / Aging
    unsigned int nfu_counter;
    unsigned char aging_byte;
} pageTableEntry;

/**
 * @brief Page Table Structure
 */
typedef struct s_pageTable {
    unsigned size;
    pageTableEntry *entries[];
} pageTable;

/**
 * @brief Translation Lookaside Buffer (TLB) Entry Structure
 */
typedef struct s_tlbEntry {
    unsigned int page_index;
    unsigned int page_frame_index;
    unsigned char frame_attributes;
} tlbEntry;

/**
 * @brief Translation Lookaside Buffer (TLB) Structure
 */
typedef struct s_tlb {
    unsigned size;
    tlbEntry *entries[];
} tlb;

/**
 * @brief Process Structure
 * * Connects a process ID to its page table
 */
typedef struct s_process {
    unsigned char process_id;
    pageTable *page_table;
} process;

/**
 * @brief Physical RAM representation
 */
typedef struct s_ram {
    unsigned int max_frames;
    unsigned int used_frames_count;
    int *frames;
} ram_storage;

/**
 * @brief Memory Management Unit (MMU) Structure
 * * Holds the current state of memory simulation and hardware pointers
 */
typedef struct s_mmu {
    tlb* tlb_p;
    process* process_p;
    ram_storage* ram;
    unsigned long global_clock;
    unsigned int fifo_pointer;
    unsigned int tlb_pointer;
} mmu;

/**
 * @brief Wrapper for the simulation bot
 */
typedef struct s_ed_209 {
    mmu* mmu_p;
} ed_209;

#endif
