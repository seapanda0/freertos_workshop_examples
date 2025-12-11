#include "main.h"
#include "cmsis_os.h"

#include "FreeRTOS.h"
#include "task.h"

int a = 0;
int b = 0;
volatile int c = 0;
volatile int d = 0;

// Do some heavy calculations to waste time
// Takes about half second to run
uint32_t WasteCpuCycles(uint32_t x){
    volatile uint32_t y = 2;
    volatile uint32_t z = 0;

    for (uint32_t i = 0; i < 1000000; i++)
    {
        z = x + y;
        x = x * 3;
        y = y + 5;
        z ^= i;
    }
    return z;
}

void task_increment_a(void *args){
	while(1){
		a = a + 1;
		c = WasteCpuCycles(a);
	}
}

void task_increment_b(void *args){
	while(1){
		b = b + 1;
		d = WasteCpuCycles(b);
	}
}
// Create our own function in this file to make our code cleaner
void system_init(){
	osKernelInitialize();

	xTaskCreate(task_increment_a, "increment_a", 100, NULL, 1, NULL);
	xTaskCreate(task_increment_b, "increment_b", 100, NULL, 1, NULL);

	osKernelStart();
}
