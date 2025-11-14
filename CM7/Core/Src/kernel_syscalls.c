#include "kernel_syscalls.h"

int sys_millisleep(uint32_t req)
{
	//Decides the time to wake up based on the requested value
	current->w_time = req + uwTick  ;
	
	//Change state from RUN to TIME_SLEEP
	current->state &= ~RUN;
	current->state &= ~TIME_SLEEP;
	current->state |= TIME_SLEEP;

	//Yield the processor
	yield();
	
	return req; //Returns the requested value to confirm its working
}

int sys_kill(pid_t pid, int sig)
{
	// This really needs to send a signal
	return 0;
}
