/**
* @file systemParameters.h
 * @brief Constants and configuration definitions for the memory system
 */
#ifndef SYSTEM_PARAMETERS
#define SYSTEM_PARAMETERS

// 1 KibiByte = 1024 Bytes
#define PAGE_SIZE_BYTES 1024
#define FRAME_SIZE_BYTES PAGE_SIZE_BYTES

// 1 MebiByte = 1024 * 1024 Bytes
#define SYSTEM_MEMORY_BYTES (1024 * 1024)

// 2^24 Bytes
#define VIRTUAL_MEMORY_BYTES (1L << 24)

// Derived quantities
#define PAGE_COUNT (VIRTUAL_MEMORY_BYTES / PAGE_SIZE_BYTES)
#define FRAME_COUNT (SYSTEM_MEMORY_BYTES / FRAME_SIZE_BYTES)

// Bit masks
#define OFFSET_BITS 10 // 10 bits for 1024 bytes
#define OFFSET_MASK 0x3FF

// Simulation timing penalties
#define TIME_RAM_ACCESS 10       // 10 Ticks for a normal hit
#define TIME_PAGE_FAULT 1000     // 1000 Ticks for a page fault (heavy penalty)

#endif
