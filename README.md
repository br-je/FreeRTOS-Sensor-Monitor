# FreeRTOS Sensor Monitor

A real-time sensor monitoring simulation developed in C using
FreeRTOS to investigate task scheduling, inter-task communication,
signal processing and fault detection.

The project explores how an RTOS can manage independent workloads,
separate sensor acquisition from processing, filter incoming data
and respond to delayed or invalid sensor readings.

## System Architecture

```mermaid
flowchart TD
    A[Temperature Sensor Task] -->|xQueueSend| B[FreeRTOS Queue]
    B -->|xQueueReceive| C[Processing Task]
    C --> D{Valid Reading?}
    C --> E[Timeout Detection]
    D -->|No| F[Sensor Fault]
    D -->|Yes| G[Moving Average Filter]
    G --> H[Temperature Classification]
    H --> I[System State Output]
    J[Heartbeat Task] --> K[System Activity Output]
```

## Task Configuration

| Task | Priority | Execution period | Function |
|---|---|---|---|
| Heartbeat | 1 | 250 ms | Indicates system activity |
| Temperature Sensor | 2 | 1000 ms | Generates simulated temperature readings |
| Processing | 1 | Event-driven | Validates, filters and classifies sensor readings |

The scheduler operates at a configured tick frequency of 1000 Hz,
providing a nominal timing resolution of 1 ms.

## Implementation

The application implements a producer-consumer architecture using
a FreeRTOS queue with a capacity of five integer readings.

The sensor task generates simulated temperatures between 20°C
and 30°C and sends them to the queue without blocking. If the queue
is full, the reading is dropped and an error message is displayed.

The processing task waits for incoming readings using
`xQueueReceive()`, with a two-second timeout to detect delayed
or missing data.

Periodic execution is implemented using `xTaskDelayUntil()` to
maintain consistent scheduling intervals.

## Signal Processing

A five-sample moving average filter is implemented using a
fixed-size circular buffer and running sum.

Each incoming valid sample replaces the oldest stored reading
once the buffer is full, allowing the average to be updated in
O(1) time without recalculating the entire buffer.

During initialisation, the average is calculated using the number
of valid samples received to avoid introducing a zero-value bias.

## Temperature Classification

Filtered temperatures are classified using configurable
thresholds and a C enumeration.

| State | Condition |
|---|---|
| NORMAL | Average below 26°C |
| WARNING | Average from 26°C to below 28°C |
| CRITICAL | Average of 28°C or above |
| SENSOR FAULT | Raw reading outside -20°C to 80°C |

These thresholds are illustrative values selected for simulation.

## Fault Detection

Two failure scenarios are implemented:

- Communication timeout when no reading is received within 2000 ms.
- Invalid sensor measurements outside the configured operating range.

A simulated fault of -99°C is injected every tenth reading to
verify fault detection and recovery.

Invalid readings are rejected before entering the circular buffer,
preventing contamination of subsequent moving averages.
Processing resumes automatically when valid readings are received.

## Example Output

```text
Raw: 28 C | Average: 28.00 C | State: CRITICAL | Tick: 2
Raw: 29 C | Average: 28.50 C | State: CRITICAL | Tick: 1002
Raw: 29 C | Average: 28.67 C | State: CRITICAL | Tick: 2002
Raw: 21 C | Average: 26.75 C | State: WARNING | Tick: 3002
Raw: 27 C | Average: 26.80 C | State: WARNING | Tick: 4002
Raw: 25 C | Average: 26.20 C | State: WARNING | Tick: 5002
Raw: 25 C | Average: 25.40 C | State: NORMAL | Tick: 6002
Raw: 30 C | Average: 25.60 C | State: NORMAL | Tick: 7002
Raw: 21 C | Average: 25.60 C | State: NORMAL | Tick: 8002
Raw: -99 C | State: SENSOR FAULT | Tick: 9002
Raw: 27 C | Average: 25.60 C | State: NORMAL | Tick: 10002
Raw: 27 C | Average: 26.00 C | State: WARNING | Tick: 11002
```

Heartbeat messages have been omitted for readability.

## Testing and Observations

| Test | Method | Observation |
|---|---|---|
| Tick frequency | Increased tick rate from 100 Hz to 1000 Hz | Heartbeat period remained constant while tick count increased |
| Task priorities | Reversed sensor and heartbeat priorities | Higher-priority task executed first when both were ready |
| Task starvation | Removed the higher-priority task's delay | Lower-priority heartbeat was prevented from executing |
| Queue timeout | Increased sensor period to 3000 ms | Processing task detected missing readings after 2000 ms |
| Timeout recovery | Allowed subsequent sensor readings to arrive | Processing resumed without restarting the scheduler |
| Moving average | Compared filtered output against calculated averages | Calculated values matched expected results |
| Circular buffer | Processed more than five consecutive readings | Oldest samples were replaced correctly |
| Classification | Compared filtered readings against configured thresholds | Correct temperature states were reported |
| Fault injection | Injected -99°C every tenth reading | Invalid readings were detected and excluded from filtering |
| Fault recovery | Resumed valid readings following injected faults | Processing continued without resetting the filter or scheduler |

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

Temperature thresholds and fault conditions are configured for
demonstration purposes.

## Planned Improvements

- Queue overflow and saturation analysis
- Execution timing and scheduling jitter measurements
- Performance evaluation under increased processing workloads

## Third-party Software

This repository includes selected source files from the
[FreeRTOS Kernel V11.2.0](https://github.com/FreeRTOS/FreeRTOS-Kernel/tree/V11.2.0),
distributed under the MIT licence.

See [kernel/LICENSE.md](kernel/LICENSE.md) for details.