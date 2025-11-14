/* USER CODE BEGIN Header */  
/**
  ******************************************************************************
  * @file    stm32h7xx_it.c
  * @brief   Interrupt Service Routines.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */ 
/* USER CODE END Header */ 
    
/* Includes ------------------------------------------------------------------*/ 
#include <stdio.h>
#include <sys/types.h>
#include <stdint.h>
#include "main.h"
#include "stm32h7xx_it.h"
#include "process.h"
#include "progs.h"
#include "kernel_syscalls.h"
/* Private includes ----------------------------------------------------------*/ 
/* USER CODE BEGIN Includes */ 
/* USER CODE END Includes */ 
    
/* Private typedef -----------------------------------------------------------*/ 
/* USER CODE BEGIN TD */ 
    
/* USER CODE END TD */ 
    
/* Private define ------------------------------------------------------------*/ 
/* USER CODE BEGIN PD */ 
#define __NR_millisleep 2
#define __NR_kill 5    
/* USER CODE END PD */ 
    
/* Private macro -------------------------------------------------------------*/ 
/* USER CODE BEGIN PM */ 
    
/* USER CODE END PM */ 
    
/* Private variables ---------------------------------------------------------*/ 
/* USER CODE BEGIN PV */ 
    
/* USER CODE END PV */ 
    
/* Private function prototypes -----------------------------------------------*/ 
/* USER CODE BEGIN PFP */ 
    
/* USER CODE END PFP */ 
    
/* Private user code ---------------------------------------------------------*/ 
/* USER CODE BEGIN 0 */ 
    
/* USER CODE END 0 */ 
    
/* External variables --------------------------------------------------------*/ 
extern PCD_HandleTypeDef hpcd_USB_OTG_FS;

 
extern MDMA_HandleTypeDef hmdma_quadspi_fifo_th;

 
extern QSPI_HandleTypeDef hqspi;

 
extern TIM_HandleTypeDef htim15;

extern UART_HandleTypeDef huart3;

 
/* USER CODE BEGIN EV */ 
    
/* USER CODE END EV */ 
    
/******************************************************************************/ 
/*           Cortex Processor Interruption and Exception Handlers          */ 
/******************************************************************************/ 
/**
  * @brief This function handles Non maskable interrupt.
  */ 
void NMI_Handler(void) 
{ 
	/* USER CODE BEGIN NonMaskableInt_IRQn 0 */ 
		    
	/* USER CODE END NonMaskableInt_IRQn 0 */ 
	/* USER CODE BEGIN NonMaskableInt_IRQn 1 */ 
	while (1)

{
}
	
 
	/* USER CODE END NonMaskableInt_IRQn 1 */ 
}


 
 
 
/**
  * @brief This function handles Hard fault interrupt.
  */ 
void HardFault_Handler(void) 
{ 
	/* USER CODE BEGIN HardFault_IRQn 0 */ 
	//Turn on LD3
	HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin, GPIO_PIN_SET);
		
	 
	/* USER CODE END HardFault_IRQn 0 */ 
	//Infinite Loop to halt processing
	while (1) {
 
		/* USER CODE BEGIN W1_HardFault_IRQn 0 */ 
		/* USER CODE END W1_HardFault_IRQn 0 */ 
	}
}


 
 
 
/**
  * @brief This function handles Memory management fault.
  */ 
void MemManage_Handler(void) 
{ 
	/* USER CODE BEGIN MemoryManagement_IRQn 0 */ 
	    
	/* USER CODE END MemoryManagement_IRQn 0 */ 
	while (1){
		/* USER CODE BEGIN W1_MemoryManagement_IRQn 0 */ 
		/* USER CODE END W1_MemoryManagement_IRQn 0 */ 
	}
	
 
}


 
 
 
/**
  * @brief This function handles Pre-fetch fault, memory access fault.
  */ 
void BusFault_Handler(void) 
{ 
	/* USER CODE BEGIN BusFault_IRQn 0 */ 
	    
	/* USER CODE END BusFault_IRQn 0 */ 
	while (1){
		/* USER CODE BEGIN W1_BusFault_IRQn 0 */ 
		/* USER CODE END W1_BusFault_IRQn 0 */ 
	}
}


 
 
 
/**
  * @brief This function handles Undefined instruction or illegal state.
  */ 
void UsageFault_Handler(void) 
{ 
	/* USER CODE BEGIN UsageFault_IRQn 0 */ 
	    
	/* USER CODE END UsageFault_IRQn 0 */ 
	while (1){
		/* USER CODE BEGIN W1_UsageFault_IRQn 0 */ 
		/* USER CODE END W1_UsageFault_IRQn 0 */ 
	}

}


 
 
 
/**
  * @brief This function handles System service call via SWI instruction.
  */ 
void SVC_Handler(void) 
{ 
	/* USER CODE BEGIN SVCall_IRQn 0 */ 
	uint32_t *psp=(uint32_t *)__get_PSP(); // Points to R0 on exception frame
	uint32_t register r0 asm("r0"); // syscall number
	pid_t pid; // PID
	int sig; // Signal to be sent
	// Add variable here
	uint32_t milliseconds; // Time to sleep in milliseconds
	
	// Act on a system call
	switch (r0) {
		// Add your code here
		case __NR_millisleep:
            		__asm__ __volatile__(
                	"str r1, %0\n\t"
                	: "=m"(milliseconds)
            		);
            		*psp = (uint32_t)sys_millisleep(milliseconds);//Uses the sys_millisleep return value to update psp
            		*(psp + 1) = 0;
            		break;
		// End new code
		case __NR_kill:
			__asm__ __volatile__ (
				"str r1,%0\n\t"
				"str r2,%1\n\t"
				: "=m" (pid), "=m" (sig)
			);
			*psp=(uint32_t)sys_kill(pid, sig); //Uses the sys_kill return value to update psp
			*(psp+1)=0;
			break;
		default:
			*psp=-1;
			*(psp+1)=-22; // Error code for invalid argument
			break;
	}
	return;   
	/* USER CODE END SVCall_IRQn 0 */ 
	/* USER CODE BEGIN SVCall_IRQn 1 */ 
	    
	/* USER CODE END SVCall_IRQn 1 */ 
} 
 
 

/**
  * @brief This function handles Debug monitor.
  */ 
void DebugMon_Handler(void) 
{ 
	/* USER CODE BEGIN DebugMonitor_IRQn 0 */ 
	    
	/* USER CODE END DebugMonitor_IRQn 0 */ 
	/* USER CODE BEGIN DebugMonitor_IRQn 1 */ 
	    
	/* USER CODE END DebugMonitor_IRQn 1 */ 
} 
 
 

/**
  * @brief This function handles Pendable request for system service.
  */
 
void __attribute__((naked)) PendSV_Handler(void) 
{ 
	/* USER CODE BEGIN PendSV_IRQn 0 */ 
	// Call function to push registers to the stack
	context_register_save();
	
 
 
	// Declare variables after pushing registers to stack
	register task_struct *next;
	register uint32_t *sp asm("sp");
	
 
 
	// Call scheduler and save return value in 'next' variable
	next = (task_struct *) schedule();
	
 
 
	// Copy and save registers R4 through R11 from the stack to current process data structure
	current->r.r4 = *(sp++);	
 	current->r.r5 = *(sp++);
 	current->r.r6 = *(sp++);
	current->r.r7 = *(sp++);
	current->r.r8 = *(sp++);
	current->r.r9 = *(sp++);
	current->r.r10 = *(sp++);
	current->r.r11 = *(sp++);
	
	// Save or restore PSP based on current and next process
	if (next == &TASK_IDLE) {
		// Save PSP to current process data structure
		current->r.sp = __get_PSP();
	} else if (current == &TASK_IDLE) {
		// Restore PSP from next process data structure
		__set_PSP(next->r.sp);
	} else {

		// Save PSP to current process data structure
		current->r.sp = __get_PSP();

		// Restore PSP from next process data structure
		__set_PSP(next->r.sp);
	}
	
 
 
	// Update 'current' variable
	current = next;

	    
	// Call function to restore registers R4 through R11 from next process data structure
	context_restore_registers(next);

	// Call function to return from exception and load PC with the value of exc_return from next process data structure
	context_switch_return(next);
	
 
	/* USER CODE END PendSV_IRQn 0 */ 
	/* USER CODE BEGIN PendSV_IRQn 1 */ 
	    
	/* USER CODE END PendSV_IRQn 1 */ 
}


 
 
 
/**
  * @brief This function handles System tick timer.
  */ 
void SysTick_Handler(void) 
{ 
	/* USER CODE BEGIN SysTick_IRQn 0 */ 
	uwTick++;
	
 
	if ((uwTick % 32 == 0) && (kready == 1)) {
		HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_2);
		yield();
	}

	/* USER CODE END SysTick_IRQn 0 */ 
	/* USER CODE BEGIN SysTick_IRQn 1 */ 
	    
	/* USER CODE END SysTick_IRQn 1 */ 
}


 
 
 
/******************************************************************************/ 
/* STM32H7xx Peripheral Interrupt Handlers                                    */ 
/* Add here the Interrupt Handlers for the used peripherals.                  */ 
/* For the available peripheral interrupt handler names,                      */ 
/* please refer to the startup file (startup_stm32h7xx.s).                    */ 
/******************************************************************************/ 
    
/**
  * @brief This function handles QUADSPI global interrupt.
  */ 
void QUADSPI_IRQHandler(void) 
{ 
	/* USER CODE BEGIN QUADSPI_IRQn 0 */ 
	    
	/* USER CODE END QUADSPI_IRQn 0 */ 
	HAL_QSPI_IRQHandler(&hqspi);
	
 
	/* USER CODE BEGIN QUADSPI_IRQn 1 */ 
	    
	/* USER CODE END QUADSPI_IRQn 1 */ 
} 
 
 

/**
  * @brief This function handles USB On The Go FS global interrupt.
  */ 


void USART3_IRQHandler(void)
{
	HAL_UART_IRQHandler(&huart3);
}

void OTG_FS_IRQHandler(void) 
{ 
	/* USER CODE BEGIN OTG_FS_IRQn 0 */ 
	    
	/* USER CODE END OTG_FS_IRQn 0 */ 
	HAL_PCD_IRQHandler(&hpcd_USB_OTG_FS);
	
 
	/* USER CODE BEGIN OTG_FS_IRQn 1 */ 
	    
	/* USER CODE END OTG_FS_IRQn 1 */ 
} 
 
 

/**
  * @brief This function handles TIM15 global interrupt.
  */ 
void TIM15_IRQHandler(void) 
{ 
	/* USER CODE BEGIN TIM15_IRQn 0 */ 
	    
	/* USER CODE END TIM15_IRQn 0 */ 
	HAL_TIM_IRQHandler(&htim15);
	
 
	/* USER CODE BEGIN TIM15_IRQn 1 */ 
	    
	/* USER CODE END TIM15_IRQn 1 */ 
} 
 
 

/**
  * @brief This function handles MDMA global interrupt.
  */ 
void MDMA_IRQHandler(void) 
{ 
	/* USER CODE BEGIN MDMA_IRQn 0 */ 
	    
	/* USER CODE END MDMA_IRQn 0 */ 
	HAL_MDMA_IRQHandler(&hmdma_quadspi_fifo_th);
	
 
	/* USER CODE BEGIN MDMA_IRQn 1 */ 
	    
	/* USER CODE END MDMA_IRQn 1 */ 
} 
 
 

/* USER CODE BEGIN 1 */ 
    
/* USER CODE END 1 */ 
