# FreeRTOS Sensor Monitor

A real-time sensor monitoring simulation developed in C using
FreeRTOS to investigate task scheduling, inter-task communication
and sensor data acquisition.

The project explores how an RTOS can manage independent workloads,
separate data acquisition from processing and respond to delayed
sensor readings.

## System Architecture

```mermaid
flowchart TD
    A[Temperature Sensor Task] -->|xQueueSend| B[FreeRTOS Queue]
    B -->|xQueueReceive| C[Processing Task]
    C --> D[Temperature Output]
    C --> E[Timeout Detection]
    F[Heartbeat Task] --> G[System Activity Output]
```

## Task Configuration

| Task | Priority | Execution period | Function |
|---|---|---|---|
| Heartbeat | 1 | 250 ms | Indicates system activity |
| Temperature Sensor | 2 | 1000 ms | Generates simulated temperature readings |
| Processing | 1 | Event-driven | Receives readings and detects timeouts |

The scheduler operates at a configured tick frequency of 1000 Hz,
providing a nominal timing resolution of 1 ms.

## Implementation

The application implements a producer-consumer architecture using
a FreeRTOS queue with a capacity of five integer readings.

The sensor task generates simulated temperatures between 20°C
and 30°C and sends them to the queue without blocking.

The processing task waits for incoming readings using
`xQueueReceive()`, with a two-second timeout to detect delayed
or missing data.

Periodic execution is implemented using `xTaskDelayUntil()` to
maintain consistent scheduling intervals.

## Testing and Observations

| Test | Method | Observation |
|---|---|---|
| Tick frequency | Increased tick rate from 100 Hz to 1000 Hz | Heartbeat period remained constant while tick count increased |
| Task priorities | Reversed sensor and heartbeat priorities | Higher-priority task executed first when both were ready |
| Task starvation | Removed the higher-priority task's delay | Lower-priority heartbeat was prevented from executing |
| Queue timeout | Increased sensor period to 3000 ms | Processing task detected missing readings after 2000 ms |
| Recovery | Allowed subsequent sensor readings to arrive | Processing resumed without restarting the scheduler |

## Development Environment

- C
- FreeRTOS Kernel V11.2.0
- Visual Studio Code
- Microsoft Visual C++ (MSVC)
- Windows x64 Simulator

## Building and Running

### Windows

Requires Visual Studio Build Tools with the Desktop development
with C++ workload.

Open the x64 Native Tools Command Prompt, navigate to the
repository directory and execute:

```cmd
run.cmd
```

### Linux / WSL

Requires GCC and POSIX threads.

```bash
bash run.sh
```

Press Ctrl+C to terminate execution.

## Limitations

Sensor readings are simulated. Desktop operating system scheduling
can introduce timing jitter, so observed timings should not be
interpreted as hardware real-time performance measurements.

## Planned Improvements

- Moving average filtering
- Sensor fault detection
- Queue overflow analysis
- Execution timing and performance measurements

## Third-party Software

This repository includes selected source files from the
[FreeRTOS Kernel V11.2.0](https://github.com/FreeRTOS/FreeRTOS-Kernel/tree/V11.2.0),
distributed under the MIT licence.

See [kernel/LICENSE.md](kernel/LICENSE.md) for details.