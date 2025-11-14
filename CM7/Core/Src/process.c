#include "process.h"

/*Global Variables---------------------------------------*/
task_struct process_table[PROC_MAX];	//Process table with max. no. of processes
task_struct *current = &TASK_IDLE;	//pointer to current process initialized to the idle task

//Function for stack initialization
void process_stack_init(task_struct * task)
{

	// Initialize stack frame
	uint32_t *sp = (uint32_t *) (task->r.sp);

	//Setting values of FPSCR and S0-S15
	for (int i = 0; i < 17; i++) {
		*(--sp) = 0;
	}

	*(--sp) = task->r.psr;
	*(--sp) = task->r.pc;
	*(--sp) = task->r.lr;
	*(--sp) = task->r.r12;
	*(--sp) = task->r.r3;
	*(--sp) = task->r.r2;
	*(--sp) = task->r.r1;
	*(--sp) = task->r.r0;

	// Update stack pointer in the task struct
	task->r.sp = (uint32_t) (sp);
}

//function that initializes the process table
void process_table_init(void)
{
	// Initialize process_table to zero
	memset(process_table, 0, sizeof(process_table));

	// Set up process_table[0] for the idle task
	process_table[0].state = RUN;
	process_table[0].r.psr = 0x01000000;
	process_table[0].exc_return = EXC_RETURN_THREAD_MSP_FPU;
	process_table[0].pid = 0;

	// Set up process_table[1] for the shell process
	process_table[1].r.sp = (uint32_t)  _eustack;
	process_table[1].sp_start = (uint32_t)  _eustack;
	process_table[1].r.lr = 0;
	process_table[1].r.pc = (uint32_t) & process_start;
	process_table[1].r.psr = 0x01000000;
	process_table[1].state = RUN;
	process_table[1].cmd =(void *)sh;
	process_table[1].exc_return = EXC_RETURN_THREAD_PSP;
	process_table[1].pid = 1;

	// Initialize the stack for process_table[1]
	process_stack_init(&process_table[1]);

	// Set up process_table[2] for the pdblink process
	process_table[2].r.sp = (uint32_t)  (_eustack - 0x800);
	process_table[2].sp_start = (uint32_t)  (_eustack - 0x800);
	process_table[2].r.lr = 0;
	process_table[2].r.pc = (uint32_t) & process_start;
	process_table[2].r.psr = 0x01000000;
	process_table[2].state = RUN;
	process_table[2].cmd =(void *)pdblink;
	process_table[2].exc_return = EXC_RETURN_THREAD_PSP;
	process_table[2].pid = 2;

	// Initialize the stack for process_table[2]
	process_stack_init(&process_table[2]);

}

//Process start function
void process_start(void)
{
	// Call the function pointed to by cmd in the current task struct
	current->cmd();

	// change process state to STOP if the function cmd points to returns
	current->state &= ~STOP;
	current->state |= STOP;

	while (1) {
		// Dead loop
	}
}

task_struct *schedule(void)
{
	//Initializing counter and next index storing variables
	uint32_t i;

	//Loop that goes thorugh all the processes in a round-robin fashion
    	for (i = (current->pid + 1) % PROC_MAX; i != current->pid; i = (i + 1) % PROC_MAX) {

		task_struct *process = &process_table[i]; //Storing current process
        	
		if((process->state & TIME_SLEEP) == TIME_SLEEP) {
			if (uwTick > process->w_time) {
				process->state &= ~RUN;
				process->state |= RUN;
            		}
        	}
		
		//See if the process is runnable
		if ((process->state & RUN) == RUN) {
			return process;
        	}
    	}
    	return &TASK_IDLE; //set to idle task if no processes are running
	
}
