/**
* @file mmu.cpp
 * @brief Memory Management Unit implementation
 * * Contains the logic for simulating memory access, TLB lookups, and page faults
 */

#include <stdio.h>
#include <stdlib.h>
#include "structs.h"
#include "paging_strategy.h"
#include "systemParameters.h"

// Constants for time (if not defined in systemParameters.h)
#ifndef TIME_PAGE_FAULT
#define TIME_PAGE_FAULT 1000
#endif
#ifndef TIME_RAM_ACCESS
#define TIME_RAM_ACCESS 10
#endif

/**
 * @brief Invalidates all TLB entries
 * * Resets the frame attributes of every entry in the TLB to 0
 * @param tlb_p Pointer to the TLB structure
 */
void flush_tlb(tlb* tlb_p) {
    for(int i=0; i < tlb_p->size; i++) {
        tlb_p->entries[i]->frame_attributes = 0;
    }
}

/**
 * @brief Updates the TLB with a new page-to-frame mapping
 * * Uses a FIFO replacement policy for the TLB entries themselves
 * @param mmu_p Pointer to the MMU structure
 * @param page_index Index of the virtual page
 * @param frame_index Index of the physical frame
 */
void update_tlb(mmu* mmu_p, unsigned int page_index, unsigned int frame_index) {
    tlbEntry* entry = mmu_p->tlb_p->entries[mmu_p->tlb_pointer];

    entry->page_index = page_index;
    entry->page_frame_index = frame_index;
    entry->frame_attributes = FLAG_TLB | FLAG_PRESENT;

    mmu_p->tlb_pointer = (mmu_p->tlb_pointer + 1) % mmu_p->tlb_p->size;
}

/**
 * @brief Simulates a memory access to a virtual address
 * * Handles TLB lookup, page table translation, page faults, and statistics
 * @param mmu_p Pointer to the MMU
 * @param virtual_addr The virtual address being accessed (bit 31 is write flag)
 * @param strategy The paging strategy to use for replacement
 * @param fault_counter Pointer to the global page fault counter
 * @return int Returns 0 on successful access
 */
int access_memory(mmu* mmu_p, unsigned int virtual_addr, paging_strategy* strategy, int* fault_counter) {
    int is_write = (virtual_addr & (1u << 31)) != 0;
    virtual_addr &= ~(1u << 31);
    unsigned int page_index = virtual_addr >> OFFSET_BITS;
    // 1. Check TLB
    for(int i=0; i < mmu_p->tlb_p->size; i++) {
        if((mmu_p->tlb_p->entries[i]->frame_attributes & FLAG_TLB) &&
            mmu_p->tlb_p->entries[i]->page_index == page_index) {

            // --- TLB HIT ---
            mmu_p->global_clock += 1;

            // IMPORTANT: If this is a write, update the M-Bit in the Page Table
            if (is_write) {
                mmu_p->process_p->page_table->entries[page_index]->frame_attributes |= FLAG_MODIFIED;
            }
            mmu_p->process_p->page_table->entries[page_index]->frame_attributes |= FLAG_REFERENCED;

            strategy->on_access(mmu_p, page_index);
            return 0;
        }
    }

    // 2. Check Page Table
    pageTableEntry* pte = mmu_p->process_p->page_table->entries[page_index];

    if (!(pte->frame_attributes & FLAG_PRESENT)) {
        // --- PAGE FAULT ---
        mmu_p->global_clock += TIME_PAGE_FAULT;
        (*fault_counter)++;

        unsigned int target_frame;

        if (mmu_p->ram->used_frames_count < mmu_p->ram->max_frames) {
            target_frame = mmu_p->ram->used_frames_count;
            mmu_p->ram->used_frames_count++;
        } else {
            // RAM FULL -> Strategy selects victim
            target_frame = strategy->select_victim(mmu_p);

            int old_page_index = mmu_p->ram->frames[target_frame];
            if (old_page_index != -1) {
                mmu_p->process_p->page_table->entries[old_page_index]->frame_attributes &= ~FLAG_PRESENT;
                mmu_p->process_p->page_table->entries[old_page_index]->frame_attributes &= ~(FLAG_REFERENCED | FLAG_MODIFIED);

                // Reset counters for clean start later
                mmu_p->process_p->page_table->entries[old_page_index]->nfu_counter = 0;
                mmu_p->process_p->page_table->entries[old_page_index]->aging_byte = 0;

                flush_tlb(mmu_p->tlb_p);
            }
        }

        // Load new page
        pte->page_frame_index = target_frame;
        pte->frame_attributes |= FLAG_PRESENT;
        mmu_p->ram->frames[target_frame] = page_index;

    } else {
        // --- RAM HIT (TLB Miss) ---
        mmu_p->global_clock += TIME_RAM_ACCESS;
    }

    // 3. Set Attributes
    pte->frame_attributes |= FLAG_REFERENCED;
    if (is_write) {
        pte->frame_attributes |= FLAG_MODIFIED;
    }

    strategy->on_access(mmu_p, page_index);
    update_tlb(mmu_p, page_index, pte->page_frame_index);

    return 0;
}
