#include <stdio.h>
#include <stdlib.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#define HEARTBEAT_PERIOD_MS 250
#define SENSOR_PERIOD_MS 1000
#define FILTER_SIZE 5

// Thresholds for temperature states (Change for testing)
#define WARNING_THRESHOLD 26.0f
#define CRITICAL_THRESHOLD 28.0f

// Assumed valid temperature range for the sensor (Change for testing)
#define SENSOR_MIN -20
#define SENSOR_MAX 80

typedef enum
{
    TEMP_NORMAL,
    TEMP_WARNING,
    TEMP_CRITICAL,
    TEMP_SENSOR_FAULT
} TemperatureState;

static QueueHandle_t temperatureQueue;

static TemperatureState classifyTemperature(float average)
{
    // Check for critical temperature
    if (average >= CRITICAL_THRESHOLD)
    {
        return TEMP_CRITICAL;
    }

    // Check for warning temperature
    if (average >= WARNING_THRESHOLD)
    {
        return TEMP_WARNING;
    }

    // Otherwise return normal
    return TEMP_NORMAL;
}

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

    unsigned int sensorCount = 0;

    for (;;)
    {
        // Generate temperature
        int temperature = 20 + (rand() % 11);

        sensorCount++;

        // Simulate sensor failure every tenth reading
        if (sensorCount % 10 == 0)
        {
            temperature = -99;
        }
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

    // Circular buffer for moving average
    int buffer[FILTER_SIZE] = {0};
    int index = 0;
    int sampleCount = 0;
    int sum = 0;
    float average = 0.0f;

    for (;;)
    {
        if (xQueueReceive(temperatureQueue,
                          &reading,
                          pdMS_TO_TICKS(2000)) == pdPASS)
        {
            // Validate incoming sensor reading
            if (reading < SENSOR_MIN || reading > SENSOR_MAX)
            {
                printf("Raw: %d C | State: SENSOR FAULT | Tick: %lu\n",
                       reading,
                       (unsigned long)xTaskGetTickCount());

                continue;
            }
            // Remove the oldest reading from the running total
            sum -= buffer[index];

            // Store the latest reading
            buffer[index] = reading;

            // Add the new reading to the running total
            sum += reading;

            // Advance the circular buffer index
            index = (index + 1) % FILTER_SIZE;

            // Track the number of valid samples
            if (sampleCount < FILTER_SIZE)
            {
                sampleCount++;
            }

            // Calculate the moving average
            average = (float)sum / sampleCount;
            TemperatureState state = classifyTemperature(average);

            const char *stateText;

            switch (state)
            {
            case TEMP_NORMAL:
                stateText = "NORMAL";
                break;

            case TEMP_WARNING:
                stateText = "WARNING";
                break;

            case TEMP_CRITICAL:
                stateText = "CRITICAL";
                break;

            case TEMP_SENSOR_FAULT:
                stateText = "SENSOR FAULT";
                break;

            default:
                stateText = "UNKNOWN";
                break;
            }

            // Display results
            printf("Raw: %d C | Average: %.2f C | State: %s | Tick: %lu\n",
                   reading,
                   average,
                   stateText,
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
