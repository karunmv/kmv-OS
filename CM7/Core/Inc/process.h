#ifndef PROCESS_H
#define PROCESS_H

#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include "stm32h7xx_hal.h"
#include "stm32h7xx_it.h"
#include "sh.h"
#include "pdblink.h"
/*Constant defines-------------------------------------*/
#define TASK_IDLE process_table[0] //Setting Idle task as the first task
#define PROC_MAX 4		//Max. number of processes

// Process states
#define UNUSED_STATE    0x00
#define TIME_SLEEP      0x01
#define IO_SLEEP        0x02
#define RUN             0x04
#define STOP            0x08
#define ZOMBIE          0x10

/*Structure Defines-------------------------------------*/

// Structure for saved core registers
typedef struct __attribute__((packed)) {
	uint32_t r0;
	uint32_t r1;
	uint32_t r2;
	uint32_t r3;
	uint32_t r4;
	uint32_t r5;
	uint32_t r6;
	uint32_t r7;
	uint32_t r8;
	uint32_t r9;
	uint32_t r10;
	uint32_t r11;
	uint32_t r12;
	uint32_t sp;		// Stack Pointer
	uint32_t lr;		// Link Register
	uint32_t pc;		// Program Counterstac<F9>
	uint32_t psr;		// Program Status Register
} register_struct;

// Structure for process information
typedef struct __attribute__((packed)) {
	uint32_t state;
	pid_t pid;
	uint32_t exc_return;
	uint32_t sp_start;
	int (*cmd)(void);
	register_struct r;
	uint32_t w_time; //Wake up time
} task_struct;

/*Variable Declarations---------------------------*/
extern volatile int kready;	// Declaration of kready with external storage
extern task_struct process_table[PROC_MAX];	//Process table with max number of processes and external storage
extern task_struct *current;	//pointer to the current process with external storage
extern const uint32_t _eustack[];	//to use _eustack as variable instead of a predefined symbol

/*Function Prototypes------------------------------------*/
void process_table_init();
task_struct *schedule();
void process_start(void);
task_struct *schedule(void);

/*Inline Function Defines--------------------------------*/
static inline void yield(void)
{
	SCB->ICSR |= (1UL << SCB_ICSR_PENDSVSET_Pos);	// Set the PENDSV bit in ICSR register

	__DSB();		// Data synchronization barrier
	__ISB();		// Instruction synchronization barrier
}

// Load the PC register from exc_return

static inline void context_switch_return(register task_struct *next)
{
	__asm__ __volatile__ (
		"LDR pc, %0\n\t"
		:
		:"m" (next->exc_return)
		:
	);
}

//Pushes registers to the stack
static inline void context_register_save()
{
	__asm__ __volatile__ (
		"PUSH {r4-r11}\n\t"
	);
}

//loads registers R4 through R11 from the next process data structure
static inline void context_restore_registers(register task_struct *next)
{
	__asm__ __volatile__ (
		"LDMIA %0, {r4-r11}\n\t"
        	:
        	: "r" (&(next->r.r4))
        	: "memory"	
	);
}

#endif
