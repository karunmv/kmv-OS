#include "user_syscalls.h"

//Defines
#define __NR_millisleep 2
#define __NR_kill 5

//Function prototypes


//Function that returns the time left to sleep
uint32_t microsleep(uint32_t time_sleep)
{	

	current->w_time = (time_sleep/1000) + uwTick  ;
	
	//Change state from RUN to TIME_SLEEP
	current->state &= ~RUN;
	current->state &= ~TIME_SLEEP;
	current->state |= TIME_SLEEP;

	//Yield the processor
	yield();
	
	return 0;
}

// Kill user space system call - does nothing in kernel space
int _kill(int pid, int sig)
{
	register uint32_t r0 asm("r0"); // IN: Syscall # - OUT: return value
	register uint32_t r1 asm("r1"); // IN: pid - OUT: errno
	register uint32_t r2 asm("r2"); // IN: sig
	int ret; // Stage return value
	// Load registers and transition to kernel space
	__asm__ __volatile__ (
		"movs %0,%3\n\t"
		"ldr %1,%4\n\t"
		"ldr %2,%5\n\t"
		"svc 42\n\t"
		: "=r" (r0), "=r" (r1), "=r" (r2)
		: "i" (__NR_kill), "m" (pid), "m" (sig)
		:
	);
	__DSB();
	__ISB();
	// We do not need to wait for the PendSV bit to clear in this function
	ret=r0; // Collect return value
	errno=r1; // & errno from kernel
	return ret;
}

// millisleep user space kernel call
int _millisleep(int req)
{
	// Your code here
    	
	// Set the wakeup time based on the requested value
    	current->w_time = uwTick + req;
	
	//Change state from RUN to TIME_SLEEP
	current->state &= ~RUN;
	current->state &= ~TIME_SLEEP;
	current->state |= TIME_SLEEP;


	// Wait for PendSV to occur for calling scheduler
	// We do not want to return until after we sleep
	// Scheduler will start the process running again an we';;
	// return in the while loop - at the moment the while
	// loop uses r3 for the test - r0 and r1 are destroyed
	// on the return context switch
	while (((SCB->ICSR)&SCB_ICSR_PENDSVSET_Msk)==SCB_ICSR_PENDSVSET_Msk);
	// More code here
	return 0; //Sleep successful
	
}
