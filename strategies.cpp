/**
* @file strategies.cpp
 * @brief Implementation of various page replacement algorithms
 * * Includes FIFO, Second Chance, LRU, NRU, NFU, and Aging
 */

#include <stdio.h>
#include <limits.h>
#include <stdlib.h>
#include "paging_strategy.h"


// --- 1. FIFO (First-In, First-Out)---

/**
 * @brief Initializes the FIFO strategy
 * @param mmu_p Pointer to the MMU
 */
void fifo_init(mmu* mmu_p) {
    mmu_p->fifo_pointer = 0;
}

/**
 * @brief Hook called on memory access for FIFO (Unused)
 * @param mmu_p Pointer to the MMU
 * @param page_index Accessed page index
 */
void fifo_on_access(mmu* mmu_p, unsigned int page_index) {}

/**
 * @brief Selects victim frame using FIFO
 * @param mmu_p Pointer to the MMU
 * @return unsigned int Victim frame index
 */
unsigned int fifo_select_victim(mmu* mmu_p) {
    unsigned int victim = mmu_p->fifo_pointer;
    mmu_p->fifo_pointer = (mmu_p->fifo_pointer + 1) % mmu_p->ram->max_frames;
    return victim;
}
paging_strategy strategy_fifo = { "FIFO", fifo_init, fifo_on_access, fifo_select_victim, NULL };

// --- 2. SECOND CHANCE---

/**
 * @brief Initializes the Second Chance strategy
 * @param mmu_p Pointer to the MMU
 */
void sc_init(mmu* mmu_p) {
    mmu_p->fifo_pointer = 0;
}

/**
 * @brief Hook called on memory access for Second Chance (Unused)
 * @param mmu_p Pointer to the MMU
 * @param page_index Accessed page index
 */
void sc_on_access(mmu* mmu_p, unsigned int page_index) {}

/**
 * @brief Selects victim frame using Second Chance algorithm
 * @param mmu_p Pointer to the MMU
 * @return unsigned int Victim frame index
 */
unsigned int sc_select_victim(mmu* mmu_p) {
    while(1) {
        int page_idx = mmu_p->ram->frames[mmu_p->fifo_pointer];
        if (page_idx == -1) return mmu_p->fifo_pointer;

        pageTableEntry* entry = mmu_p->process_p->page_table->entries[page_idx];

        if (entry->frame_attributes & FLAG_REFERENCED) {
            entry->frame_attributes &= ~FLAG_REFERENCED;
            mmu_p->fifo_pointer = (mmu_p->fifo_pointer + 1) % mmu_p->ram->max_frames;
        } else {
            unsigned int victim = mmu_p->fifo_pointer;
            mmu_p->fifo_pointer = (mmu_p->fifo_pointer + 1) % mmu_p->ram->max_frames;
            return victim;
        }
    }
}
paging_strategy strategy_second_chance = { "Second Chance", sc_init, sc_on_access, sc_select_victim, NULL };

// --- 3. LRU (Least Recently Used)---

/**
 * @brief Initializes the LRU strategy
 * @param mmu_p Pointer to the MMU
 */
void lru_init(mmu* mmu_p) {}

/**
 * @brief Hook called on memory access for LRU
 * * Updates the last access timestamp for the given page
 * @param mmu_p Pointer to the MMU
 * @param page_index Accessed page index
 */
void lru_on_access(mmu* mmu_p, unsigned int page_index) {
    mmu_p->process_p->page_table->entries[page_index]->last_access_timestamp = mmu_p->global_clock;
}

/**
 * @brief Selects victim frame using LRU algorithm
 * @param mmu_p Pointer to the MMU
 * @return unsigned int Victim frame index
 */
unsigned int lru_select_victim(mmu* mmu_p) {
    unsigned long oldest = ULONG_MAX;
    unsigned int victim = 0;
    for (unsigned int i = 0; i < mmu_p->ram->max_frames; i++) {
        int p_idx = mmu_p->ram->frames[i];
        if (p_idx != -1) {
            if (mmu_p->process_p->page_table->entries[p_idx]->last_access_timestamp < oldest) {
                oldest = mmu_p->process_p->page_table->entries[p_idx]->last_access_timestamp;
                victim = i;
            }
        }
    }
    return victim;
}
paging_strategy strategy_lru = { "LRU", lru_init, lru_on_access, lru_select_victim, NULL };

// --- 4. NRU (Not Recently Used)---


/**
 * @brief Initializes the NRU strategy
 * @param mmu_p Pointer to the MMU
 */
void nru_init(mmu* mmu_p) {
}

/**
 * @brief Hook called on memory access for NRU (Unused)
 * @param mmu_p Pointer to the MMU
 * @param page_index Accessed page index
 */
void nru_on_access(mmu* mmu_p, unsigned int page_index) {}

/**
 * @brief Timer tick for NRU
 * * Periodically clears the referenced bits of all pages
 * @param mmu_p Pointer to the MMU
 */
void nru_on_timer_tick(mmu* mmu_p) {
    for(int i=0; i<mmu_p->process_p->page_table->size; i++) {
        mmu_p->process_p->page_table->entries[i]->frame_attributes &= ~FLAG_REFERENCED;
    }
}

/**
 * @brief Selects victim frame using NRU algorithm
 * @param mmu_p Pointer to the MMU
 * @return unsigned int Victim frame index
 */
unsigned int nru_select_victim(mmu* mmu_p) {
    unsigned int victim = 0;
    int lowest_class = 4;

    for (unsigned int i = 0; i < mmu_p->ram->max_frames; i++) {
        int p_idx = mmu_p->ram->frames[i];
        if (p_idx != -1) {
            unsigned char attrs = mmu_p->process_p->page_table->entries[p_idx]->frame_attributes;
            int r = (attrs & FLAG_REFERENCED) ? 1 : 0;
            int m = (attrs & FLAG_MODIFIED) ? 1 : 0;
            int current_class = (r * 2) + m;

            if (current_class < lowest_class) {
                lowest_class = current_class;
                victim = i;
                if (lowest_class == 0) break;
            }
        }
    }
    return victim;
}
paging_strategy strategy_nru = { "NRU", nru_init, nru_on_access, nru_select_victim, nru_on_timer_tick };

// --- HELPER FUNCTION FOR NFU AND AGING ---

/**
 * @brief Updates counters for NFU or bits for Aging algorithm
 * @param mmu_p Pointer to the MMU
 * @param is_aging Flag indicating if aging mode is active (1) or just NFU (0)
 */
void update_counters(mmu* mmu_p, int is_aging) {
    for (unsigned int i = 0; i < mmu_p->ram->max_frames; i++) {
        int p_idx = mmu_p->ram->frames[i];
        if (p_idx != -1) {
            pageTableEntry* entry = mmu_p->process_p->page_table->entries[p_idx];
            int r = (entry->frame_attributes & FLAG_REFERENCED) ? 1 : 0;

            if (is_aging) {
                entry->aging_byte = (entry->aging_byte >> 1) | (r << 7);
            } else {
                if(r) entry->nfu_counter++;
            }
            entry->frame_attributes &= ~FLAG_REFERENCED;
        }
    }
}

// --- 5. NFU (Not Frequently Used)---

/**
 * @brief Initializes the NFU strategy
 * @param mmu_p Pointer to the MMU
 */
void nfu_init(mmu* mmu_p) {
    for(int i=0; i<mmu_p->process_p->page_table->size; i++)
        mmu_p->process_p->page_table->entries[i]->nfu_counter = 0;
}

/**
 * @brief Hook called on memory access for NFU (Unused)
 * @param mmu_p Pointer to the MMU
 * @param page_index Accessed page index
 */
void nfu_on_access(mmu* mmu_p, unsigned int page_index) {}

/**
 * @brief Timer tick for NFU
 * * Updates the access frequency counters
 * @param mmu_p Pointer to the MMU
 */
void nfu_on_timer_tick(mmu* mmu_p) {
    update_counters(mmu_p, 0);
}

/**
 * @brief Selects victim frame using NFU algorithm
 * @param mmu_p Pointer to the MMU
 * @return unsigned int Victim frame index
 */
unsigned int nfu_select_victim(mmu* mmu_p) {
    unsigned int min_val = UINT_MAX;
    unsigned int victim = 0;

    for (unsigned int i = 0; i < mmu_p->ram->max_frames; i++) {
        int p_idx = mmu_p->ram->frames[i];
        if (p_idx != -1) {
            unsigned int val = mmu_p->process_p->page_table->entries[p_idx]->nfu_counter;
            if (val < min_val) {
                min_val = val;
                victim = i;
            }
        }
    }
    return victim;
}
paging_strategy strategy_nfu = { "NFU", nfu_init, nfu_on_access, nfu_select_victim, nfu_on_timer_tick };

// --- 6. AGING (NFU with Aging)---

/**
 * @brief Initializes the Aging strategy
 * @param mmu_p Pointer to the MMU
 */
void aging_init(mmu* mmu_p) {
    for(int i=0; i<mmu_p->process_p->page_table->size; i++)
        mmu_p->process_p->page_table->entries[i]->aging_byte = 0;
}

/**
 * @brief Hook called on memory access for Aging (Unused)
 * @param mmu_p Pointer to the MMU
 * @param page_index Accessed page index
 */
void aging_on_access(mmu* mmu_p, unsigned int page_index) {}

/**
 * @brief Timer tick for Aging
 * * Updates the aging history bits
 * @param mmu_p Pointer to the MMU
 */
void aging_on_timer_tick(mmu* mmu_p) {
    update_counters(mmu_p, 1);
}

/**
 * @brief Selects victim frame using Aging algorithm
 * @param mmu_p Pointer to the MMU
 * @return unsigned int Victim frame index
 */
unsigned int aging_select_victim(mmu* mmu_p) {
    unsigned char min_val = 255;
    unsigned int victim = 0;

    for (unsigned int i = 0; i < mmu_p->ram->max_frames; i++) {
        int p_idx = mmu_p->ram->frames[i];
        if (p_idx != -1) {
            unsigned char val = mmu_p->process_p->page_table->entries[p_idx]->aging_byte;
            if (val < min_val) {
                min_val = val;
                victim = i;
            }
        }
    }
    return victim;
}
paging_strategy strategy_aging = { "Aging", aging_init, aging_on_access, aging_select_victim, aging_on_timer_tick };
