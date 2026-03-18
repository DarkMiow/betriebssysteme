/**
* @file createStructs.cpp
 * @brief Implementation of memory management structure creation and deletion
 * * Contains functions to allocate and free memory for the simulation structs
 */

#include <stdlib.h>
#include "structs.h"
#include "systemParameters.h"
#include "createStructs.h"

#define ALLOCATION_ERROR 22

/**
 * @brief Creates and initializes a page table
 * @param size The number of entries in the page table
 * @return pageTable* Pointer to the newly allocated page table
 */
pageTable *createPageTable (unsigned size) {
    pageTable *pt = static_cast<s_pageTable*>(calloc( 1, sizeof(pageTable) + sizeof(pageTableEntry*) * size));
    if ( pt == NULL ) exit(ALLOCATION_ERROR);
    pt -> size = size;

    for ( size_t index = 0; index < size; index++) {
        pt -> entries[index] = static_cast<s_pageTableEntry*>(calloc ( 1, sizeof(pageTableEntry) ));
        if (pt->entries[index] == NULL) exit(ALLOCATION_ERROR);

        // IMPORTANT: Do not assign frames! Set everything to 0/Invalid.
        pt->entries[index]->frame_attributes = 0;
        pt->entries[index]->page_frame_index = 0;
    }
    return pt;
}

/**
 * @brief Creates and initializes a Translation Lookaside Buffer (TLB)
 * @param size The number of entries in the TLB
 * @return tlb* Pointer to the newly allocated TLB
 */
tlb *createTLB (unsigned int size) {
    tlb *t = static_cast<s_tlb*>(calloc( 1, sizeof(tlb) + sizeof(tlbEntry*) * size ));
    if ( t == NULL ) exit(ALLOCATION_ERROR);
    t -> size = size;
    for (size_t index = 0; index < size; index++) {
        t->entries[index] = static_cast<s_tlbEntry*>(calloc(1, sizeof(tlbEntry)));
    }
    return t;
}

/**
 * @brief Creates a process and its associated page table
 * @param id The process ID
 * @return process* Pointer to the newly allocated process
 */
process *createProcess (unsigned char id) {
    process *p = static_cast<s_process*>(calloc( 1, sizeof(process) ));
    if (p == NULL) exit(ALLOCATION_ERROR);
    p -> process_id = id;
    p->page_table = createPageTable(PAGE_COUNT);
    return p;
}

/**
 * @brief Creates and initializes the physical RAM representation
 * @param num_frames The maximum number of physical frames available
 * @return ram_storage* Pointer to the newly allocated RAM storage
 */
ram_storage *createRAM(unsigned int num_frames) {
    ram_storage *r = (ram_storage*)calloc(1, sizeof(ram_storage));
    r->max_frames = num_frames;
    r->frames = (int*)calloc(num_frames, sizeof(int)); // Dynamic allocation
    for(int i=0; i < num_frames; i++) {
        r->frames[i] = -1;
    }
    return r;
}

/**
 * @brief Frees allocated memory for a page table
 * @param pt Pointer to the page table
 */
void freePageTable(pageTable *pt) {
    if (pt == NULL) return;
    for (size_t i = 0; i < pt->size; i++) free(pt->entries[i]);
    free(pt);
}

/**
 * @brief Frees allocated memory for a TLB
 * @param tlb_p Pointer to the TLB
 */
void freeTLB(tlb *tlb_p) {
    if (tlb_p == NULL) return;
    for (size_t i = 0; i < tlb_p->size; i++) free(tlb_p->entries[i]);
    free(tlb_p);
}

/**
 * @brief Frees allocated memory for a process
 * @param p Pointer to the process
 */
void freeProcess(process *p) {
    if (p == NULL) return;
    freePageTable(p->page_table);
    free(p);
}

/**
 * @brief Frees allocated memory for RAM storage
 * @param ram Pointer to the RAM storage
 */
void freeRAM(ram_storage *ram) {
    free(ram);
}

/**
 * @brief Frees all memory associated with the main simulation bot (ED-209)
 * @param ed Pointer to the ED-209 struct
 */
void freeED209(ed_209 *ed) {
    if (ed == NULL) return;
    freeTLB(ed->mmu_p->tlb_p);
    freeProcess(ed->mmu_p->process_p);
    freeRAM(ed->mmu_p->ram);
    free(ed->mmu_p);
    free(ed);
}
