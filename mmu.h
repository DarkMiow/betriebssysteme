#ifndef MMU_H
#define MMU_H

#include "structs.h"
#include "paging_strategy.h"

// This is the ONLY declaration you need
void flush_tlb(tlb* tlb_p);
int access_memory(mmu* mmu_p, unsigned int virtual_addr, paging_strategy* strategy, int* fault_counter);

#endif
