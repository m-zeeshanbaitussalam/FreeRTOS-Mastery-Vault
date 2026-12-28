# FreeRTOS-Mastery-Vault

<p align="center"><img src="assets/social_preview.png" alt="FreeRTOS-Mastery-Vault banner" width="100%" /></p>

[![CI](https://github.com/m-zeeshanbaitussalam/FreeRTOS-Mastery-Vault/actions/workflows/ci.yml/badge.svg)](https://github.com/m-zeeshanbaitussalam/FreeRTOS-Mastery-Vault/actions/workflows/ci.yml)
[![Live Portal](https://img.shields.io/badge/Live%20Portal-GitHub%20Pages-0ea5e9)](https://m-zeeshanbaitussalam.github.io/FreeRTOS-Mastery-Vault/)
[![22 Labs](https://img.shields.io/badge/Labs-12%20ESP32--S3%20%2B%2010%20C-4ade80)](code_examples/)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)

**Interactive FreeRTOS Mastery Portal, Drill App, PDF Workbook Suite & Code Vault** — covering kernel scheduling, static zero-heap allocation, queues/buffers, mutex priority inheritance, ISRs, software timers, and ESP32-S3 dual-core SMP.

### Live Interactive Study Portal
- **[Main Portal (Index)](https://m-zeeshanbaitussalam.github.io/FreeRTOS-Mastery-Vault/)**
- **[Interactive Drill App](https://m-zeeshanbaitussalam.github.io/FreeRTOS-Mastery-Vault/drill_app.html)**
- **[Flashcards Deck](https://m-zeeshanbaitussalam.github.io/FreeRTOS-Mastery-Vault/flashcards.html)**
- **[Start Here Guide](https://m-zeeshanbaitussalam.github.io/FreeRTOS-Mastery-Vault/START_HERE_How_to_Use_This_Kit.html)**

---

## Code Lab Index (`22` Labs + Reference `FreeRTOSConfig.h`)

### ESP32-S3 Arduino Dual-Core Labs (`code_examples/ESP32_S3_Arduino/`)
| # | Sketch | Topic |
|---:|---|---|
| 01 | `Ex01_DualCore_Blink_Tasks.ino` | Preemptive multitasking pinned to ESP32-S3 cores |
| 02 | `Ex02_DelayUntil_ZeroDrift.ino` | `vTaskDelay()` drift vs. exact periodic `xTaskDelayUntil()` |
| 03 | `Ex03_Stack_Watermark_Monitor.ino` | Stack high-water mark auditing & heap telemetry |
| 04 | `Ex04_Static_ZeroHeap_Task.ino` | `StaticTask_t` & `StaticQueue_t` zero-heap allocation |
| 05 | `Ex05_Queue_Sensor_Pipeline.ino` | Multi-producer structured copy-by-value sensor queue |
| 06 | `Ex06_QueueSet_And_Mailbox.ino` | `QueueSet` multiplexer (command queue + alert semaphore) |
| 07 | `Ex07_Stream_Message_Buffer.ino` | Lock-free SPSC `StreamBuffer` + framed `MessageBuffer` |
| 08 | `Ex08_Mutex_Priority_Inherit.ino` | Priority inheritance proof on contended mutex |
| 09 | `Ex09_TaskNotify_And_Barrier.ino` | `EventGroupSync` startup barrier + direct task notifications |
| 10 | `Ex10_GPIO_ISR_And_SW_Timer.ino` | `IRAM_ATTR` deferred GPIO ISR + `vTaskNotifyGiveFromISR` |
| 11 | `Ex11_SMP_Spinlock_DualCore.ino` | Cross-core spinlock protection (Core 0 / Core 1) |
| 12 | `Ex12_Capstone_Telemetry_Node.ino` | Full integrated industrial telemetry node capstone |

### Portable Vanilla C Labs (`code_examples/Vanilla_C/`)
| File | Focus |
|---|---|
| `FreeRTOSConfig.h` | Reference Cortex-M4/M7 production configuration |
| `ex01_tasks_preemption.c` | Preemptive tasks, priorities & time-slicing |
| `ex02_delay_until_control.c` | Zero-drift periodic control loop |
| `ex03_stack_watermark_hooks.c` | Stack watermark audit & overflow hook |
| `ex04_static_zero_heap.c` | Zero-heap safety-critical static allocation |
| `ex05_queue_struct_vs_ptr.c` | Structured copy-by-value queue pipeline |
| `ex06_queueset_and_mailbox.c` | `QueueSet` multiplexer + length-1 overwrite mailbox |
| `ex07_stream_and_message_buffers.c` | Lock-free SPSC stream & message buffers |
| `ex08_mutex_priority_inheritance.c` | Priority inheritance & deadlock-safe lock ordering |
| `ex09_notify_and_eventgroup.c` | Direct task notification + rendezvous barrier |
| `ex10_isr_deferred_timers.c` | Deferred `*FromISR` + software timer watchdog |

---

## Workbook & Study Assets (`docs/`)
- **Grand Protocol (`00_Distinction_Grand_Protocol/`):** `Vol_00` Master Manual · `Vol_14` 2-Page Crib Sheet · `Vol_17` 60-Day Roadmap · `Vol_18` Production Firmware Style & Audit Guide
- **Topical Workbooks (`01_Topical_Workbooks/`):** `Vol_01` Kernel & Tasks · `Vol_02` Memory & Static Alloc · `Vol_03` Queues & Buffers · `Vol_04` Sync/Mutex/Notify · `Vol_05` ISRs & Timers · `Vol_06` SMP & Low Power · `Vol_10` Timing & Trace Pack · `Vol_11` FreeRTOS v10/v11 SMP Watchlist · `Vol_12` Architecture Synthesis · `Vol_13` Hard Real-Time Discriminators · `Vol_15` Buggy Firmware Audits · `Vol_16` 25 Daily Bug-Killer Warmups
- **Practice Tools:** `Anki_Deck.csv`, `Mistake_Log_and_Distinction_Tracker.xlsx`, `drill_app.html`, `flashcards.html`

## How to Use
- **Browser portal:** Open the live GitHub Pages links above, or clone and serve `docs/` with `python -m http.server`.
- **Arduino IDE (ESP32-S3):** Open any folder inside `code_examples/ESP32_S3_Arduino/`, select your ESP32-S3 board, and flash.
- **Vanilla C:** Drop `FreeRTOSConfig.h` and any `ex*.c` into your FreeRTOS Kernel port (Cortex-M / POSIX simulator).

## Author & License
Authored by **Muhammad Zeeshan** ([GitHub](https://github.com/m-zeeshanbaitussalam)) · [MIT License](LICENSE)
