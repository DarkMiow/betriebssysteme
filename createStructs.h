/**
* @file createStructs.h
 * @brief Header for structure creation and deletion
 */

#ifndef CREATE_FUNCTIONS
#define CREATE_FUNCTIONS

#include "structs.h"

// Creation functions

pageTable *createPageTable (unsigned size);
tlb *createTLB (unsigned size);
process *createProcess (unsigned char id);
ram_storage *createRAM(unsigned int frame_count);

// Deallocation functions
void freePageTable(pageTable *pt);
void freeTLB(tlb *tlb_p);
void freeProcess(process *p);
void freeRAM(ram_storage *ram);
void freeED209(ed_209 *ed);

#endif
