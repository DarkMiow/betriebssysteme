/**
* @file paging_strategy.h
 * @brief Definition of the paging strategy interface
 * * Declares the structure and global instances for various page replacement algorithms
 */

#ifndef PAGING_STRATEGY_H
#define PAGING_STRATEGY_H

#include "structs.h"

/**
 * @brief Paging Strategy Interface
 * * Struct holding function pointers to define a complete page replacement strategy
 */
typedef struct {
    const char* name;
    void (*init)(struct s_mmu*);
    void (*on_access)(struct s_mmu*, unsigned int);
    unsigned int (*select_victim)(struct s_mmu*);
    void (*on_timer_tick)(struct s_mmu*);
} paging_strategy;

// Strategy instances declarations
extern paging_strategy strategy_fifo;
extern paging_strategy strategy_lru;
extern paging_strategy strategy_second_chance;
extern paging_strategy strategy_nru;
extern paging_strategy strategy_nfu;
extern paging_strategy strategy_aging;

#endif
