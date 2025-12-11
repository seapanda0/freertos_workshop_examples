#include "main.h"
#include "cmsis_os.h"

#include "FreeRTOS.h"
#include "task.h"

TaskHandle_t task_toggle_on_press_handler;

// Our ISR to be executed when button is pressed
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
	BaseType_t xHigherPriorityTaskWoken;
	xHigherPriorityTaskWoken = pdFALSE;

	// Send a notification to the waiting task
	vTaskNotifyGiveFromISR(task_toggle_on_press_handler, &xHigherPriorityTaskWoken);
	// Tell the scheduler to perform a context switch
	portYIELD_FROM_ISR( xHigherPriorityTaskWoken );
}

void task_toggle_on_press(void * args){
	while(1){
		// Wait for notification to arrive
		// The GPIO will not toggle unless a notification arrives
		ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
		HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_9);
		HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_10);
	}
}

// Unrelated task running at the same time
void task_blink_a8(void *args){
	while(1){
		HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_8);
		vTaskDelay(100);
	}
}
// Create our own function in this file to make our code cleaner
void system_init(){
	osKernelInitialize();

	xTaskCreate(task_blink_a8, "blink_a8", 100, NULL, 1, NULL);
	xTaskCreate(task_toggle_on_press, "toggle_on_press", 100, NULL, 5, &task_toggle_on_press_handler);

	osKernelStart();
}
