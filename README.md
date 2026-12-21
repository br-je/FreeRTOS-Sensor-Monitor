# FreeRTOS sensor monitor • First task

Open main.c in your editor. The heartbeat is the only application task. The scheduler also creates an idle task.

## Windows with Visual Studio Build Tools

Use Visual Studio 2022 or newer with the Desktop development with C++ workload. VS Code alone does not include the compiler. Open the x64 Native Tools Command Prompt from Start. In the folder containing main.c run:

    run.cmd

## Linux or Ubuntu under WSL

If GCC is missing, run sudo apt update and then sudo apt install build-essential.
From the extracted project folder run:

    bash run.sh

## Experiment

Stop with Ctrl+C. Change PERIOD_MS from 1000 to 250 in main.c and run the same command again. At 100 ticks per second the expected gap changes from 100 to 25 ticks. Compare consecutive lines. Desktop scheduling can introduce jitter. These readings are kernel ticks, not a hardware timing benchmark.

xTaskCreate registers the task. vTaskStartScheduler starts scheduling. xTaskDelayUntil updates lastWake and waits for the next planned release, so small delays need not accumulate.

## Source

The kernel folder contains selected source files and headers from https://github.com/FreeRTOS/FreeRTOS-Kernel/tree/V11.2.0 including the Windows and POSIX ports and heap_4. See kernel/LICENSE.md. The build uses only the port for your platform.
