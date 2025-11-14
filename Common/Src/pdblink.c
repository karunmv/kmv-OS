#include "pdblink.h"

void pdblink(void)
{
	//Blink LED
	while(1){
		HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_3);
		microsleep(1000000);
	}
}
