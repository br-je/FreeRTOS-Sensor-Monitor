#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#define HEARTBEAT_PERIOD_MS 250
#define SENSOR_PERIOD_MS 1000

static QueueHandle_t temperatureQueue;

static void heartbeat(void *argument)
{
    (void)argument;
    unsigned long count = 0;
    TickType_t lastWake = xTaskGetTickCount();

    for (;;)
    {
        printf("Heartbeat %lu | tick %lu\n", ++count,
               (unsigned long)xTaskGetTickCount());
        fflush(stdout);

        // Block until the next scheduled wake time. Other tasks can run.
        xTaskDelayUntil(&lastWake, pdMS_TO_TICKS(HEARTBEAT_PERIOD_MS));
    }
}

static void temperatureSensor(void *argument)
{
    (void)argument;

    TickType_t lastwake = xTaskGetTickCount();

    for (;;)
    {
        // Generate temperature
        int temperature = 20 + (rand() % 11);
        // Send temperature to queue, dropping if full
        if (xQueueSend(temperatureQueue, &temperature, 0) != pdPASS)
        {
            printf("Queue full - reading dropped\n");
        }
        // Block until next execution
        xTaskDelayUntil(&lastwake, pdMS_TO_TICKS(SENSOR_PERIOD_MS));
    }
}

static void processTemperature(void *argument)
{
    (void)argument;

    int reading;

    for (;;)
    {
        if (xQueueReceive(temperatureQueue,
                          &reading,
                          pdMS_TO_TICKS(2000)) == pdPASS)
        {
            printf("Received %d C | tick %lu\n",
                   reading,
                   (unsigned long)xTaskGetTickCount());
        }
        else
        {
            printf("No reading for 2 seconds\n");
        }
    }
}

int main(void)
{
    temperatureQueue = xQueueCreate(5, sizeof(int));

    if (temperatureQueue == NULL)
    {
        fprintf(stderr, "Could not create temperature queue.\n");
        return 1;
    }

    // Function, task name, stack depth, argument, priority, optional handle.
    if (xTaskCreate(heartbeat, "Heartbeat", configMINIMAL_STACK_SIZE,
                    NULL, 1, NULL) != pdPASS)
    {
        fprintf(stderr, "Could not create heartbeat task.\n");
        return 1;
    }
    if (xTaskCreate(temperatureSensor, "Temperature Sensor", configMINIMAL_STACK_SIZE,
                    NULL, 2, NULL) != pdPASS)
    {
        fprintf(stderr, "Could not create temperature sensor task.\n");
        return 1;
    }
    if (xTaskCreate(processTemperature, "Processing", configMINIMAL_STACK_SIZE,
                    NULL, 1, NULL) != pdPASS)
    {
        fprintf(stderr, "Could not create temperature processing task.\n");
        return 1;
    }
    vTaskStartScheduler();
    fprintf(stderr, "Scheduler stopped or failed to start.\n");
    return 1;
}
