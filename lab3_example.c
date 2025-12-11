#include "main.h"
#include "cmsis_os.h"

#include "FreeRTOS.h"
#include "task.h"

int a = 0;
int b = 0;

void task_increment_a(void *args){
	while(1){
		a = a + 1;
		vTaskDelay(1000);
	}
}

void task_increment_b(void *args){
	while(1){
		b = b + 1;
		vTaskDelay(2000);
	}
}
// Create our own function in this file to make our code cleaner
void system_init(){
	osKernelInitialize();

	xTaskCreate(task_increment_a, "increment_a", 100, NULL, 1, NULL);
	xTaskCreate(task_increment_b, "increment_b", 100, NULL, 1, NULL);

	osKernelStart();
}
