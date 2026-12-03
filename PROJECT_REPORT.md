# ACADEMIC PROJECT REPORT

## PROJECT TITLE:
# DESIGN AND IMPLEMENTATION OF AN INTERACTIVE MULTILEVEL FEEDBACK QUEUE (MLFQ) CPU SCHEDULING SIMULATOR

**Course:** Operating Systems Laboratory / Theory  
**Degree:** Bachelor of Technology (B.Tech) in Computer Science & Engineering  
**Academic Year:** 2026 – End-Semester Submission  

---

## 1. ABSTRACT

CPU scheduling is a fundamental task of the Operating System kernel that dictates which process in the ready queue is assigned the central processing unit (CPU). Classical scheduling algorithms like First-Come First-Served (FCFS), Shortest Job First (SJF), and Round Robin (RR) each carry inherent limitations: FCFS suffers from the convoy effect; SJF requires unrealistic clairvoyance regarding future process burst times; and pure Round Robin struggles to distinguish between I/O-bound interactive tasks and CPU-bound background computations.

This project presents the design, development, and mathematical validation of an interactive web-based simulator for the **Multilevel Feedback Queue (MLFQ)** CPU scheduling algorithm. The application implements a 3-tier feedback queue architecture utilizing Round Robin scheduling with increasing time quanta at higher priority levels and First-Come First-Served (FCFS) scheduling at the lowest tier. It supports dynamic process demotion, immediate preemption upon higher-priority process arrival, and periodic priority boosting (aging) to eliminate process starvation. The application features an interactive step-by-step playback engine, dynamic visualization of process migration across queues, real-time event logging, an automated Gantt chart generator, and a performance analytics dashboard computing Completion Time (CT), Turnaround Time (TAT), Waiting Time (WT), Response Time (RT), CPU Utilization, and Throughput.

---

## 2. PROBLEM STATEMENT

In multi-programmed, time-sharing operating systems, two competing performance goals must be met simultaneously:
1. **Minimizing Turnaround Time** for all tasks (favoring shorter jobs first).
2. **Minimizing Response Time** for interactive user tasks (requiring frequent, immediate CPU slices).

Algorithms like Shortest Job First (SJF) or Shortest Remaining Time First (SRTF) provide optimal average turnaround times, but they assume that the operating system has prior knowledge of the CPU burst time of each process. In real-world computing environments, the kernel has **no advance knowledge** of how long an incoming process will execute before yielding the CPU or completing.

Furthermore, static Multilevel Queue (MLQ) scheduling locks processes into fixed priority queues upon creation, creating rigid partitions where lower-priority queues can suffer indefinite starvation if a continuous stream of higher-priority jobs enters the system. 

Therefore, there is a clear academic and practical need to implement and demonstrate an adaptive algorithm—the **Multilevel Feedback Queue (MLFQ)**—that dynamically learns process behavior at runtime, prioritizes interactive tasks, penalizes long batch tasks, and guarantees starvation prevention through periodic priority boosting.

---

## 3. PROJECT OBJECTIVES

The core objectives of this project are:
1. **Algorithmic Correctness:** To implement a technically accurate, discrete-time simulation of the MLFQ algorithm supporting configurable priority queues, preemption, and demotion.
2. **Dynamic Behavior Tracking:** To simulate the runtime learning mechanism of MLFQ, whereby CPU-bound jobs are progressively demoted across queues while short jobs finish with near-zero response latency.
3. **Starvation Prevention:** To implement and demonstrate aging via periodic Priority Boost ($S$), rescuing long-waiting processes from lower tiers.
4. **Visual & Intuitive Representation:** To create an engaging, animated visual interface where students and faculty can watch processes enter Queue 1, get scheduled into the CPU Core, experience preemption, demote to Queue 2 and Queue 3, and terminate into a completed tray.
5. **Accurate Gantt Chart Generation:** To generate a chronologically correct Gantt chart reflecting every CPU time unit, process switches, and idle cycles.
6. **Performance Metric Evaluation:** To calculate and display standard Operating Systems metrics (CT, TAT, WT, RT, CPU Utilization %, Throughput) based on rigorous mathematical definitions.
7. **Educational Utility:** To provide built-in demonstration scenarios and an educational module explaining key OS concepts and Viva Voce questions for examination readiness.

---

## 4. LITERATURE REVIEW & BACKGROUND

### 4.1 Historical Context
The Multilevel Feedback Queue was first introduced by **Fernando J. Corbató** in 1962 as part of the Compatible Time-Sharing System (CTSS) at MIT, for which he was awarded the ACM A.M. Turing Award in 1990. It subsequently became the foundational scheduling paradigm in UNIX SVR4, modern Linux schedulers, Windows NT/10/11, and macOS Darwin.

### 4.2 Traditional Scheduling Comparison

| Algorithm | Preemptive? | Prior Knowledge of Burst Time Required? | Starvation Possible? | Primary Strength | Primary Weakness |
| :--- | :---: | :---: | :---: | :--- | :--- |
| **FCFS** | No | No | No | Simplicity, zero overhead | Convoy effect, poor response |
| **SJF / SRTF** | Optional | **Yes** (Unrealistic in general OS) | Yes | Minimizes average turnaround time | Starves long jobs, impossible to predict bursts |
| **Round Robin** | Yes | No | No | Fair, responsive to interactive jobs | Degrades if quantum is too large or too small |
| **Static MLQ** | Yes | No | **Yes** | Separates foreground from background | Inflexible, permanent queue assignment |
| **MLFQ** | **Yes** | **No (Adaptive runtime learning)** | **No (With Priority Boost)** | **Approximates SJF, excellent response, fair** | More complex tuning parameters |

---

## 5. PROPOSED METHODOLOGY & SYSTEM ARCHITECTURE

### 5.1 System Architecture

The application is structured into four distinct, loosely coupled layers:

```
+--------------------------------------------------------------------------+
|                          PRESENTATION LAYER                              |
|   - Dashboard Hero        - Process Input Form    - Playback Bar         |
|   - Multi-Queue Visualizer- CPU Core Widget       - Gantt Chart Canvas   |
|   - Performance Table     - Educational Module    - Theme Controller     |
+--------------------------------------------------------------------------+
                                     |
                                     v
+--------------------------------------------------------------------------+
|                         APPLICATION UI CONTROLLER                        |
|   - js/ui.js: DOM event binding, playback intervals, speed throttling    |
|   - State synchronization between Engine and Visualizer                  |
+--------------------------------------------------------------------------+
                                     |
                                     v
+--------------------------------------------------------------------------+
|                          CORE SCHEDULING ENGINE                          |
|   - js/mlfq.js (MLFQEngine): Deterministic discrete-time simulation      |
|   - Queue arrays, preemption detector, demotion logic, priority booster  |
|   - Mathematical metric calculator (CT, TAT, WT, RT, Utilization)       |
+--------------------------------------------------------------------------+
                                     |
                                     v
+--------------------------------------------------------------------------+
|                        DATA & EDUCATIONAL REPOSITORY                     |
|   - js/samples.js: Pre-configured test workloads (Classic, Starvation)   |
|   - js/learn.js: 10 OS concepts, step-by-step walkthrough trace, Viva Q&A|
+--------------------------------------------------------------------------+
```

### 5.2 The 5 Golden Rules of MLFQ Implemented

1. **Rule 1 (Strict Priority):** If $\text{Priority}(A) > \text{Priority}(B)$, process $A$ executes and process $B$ waits.
2. **Rule 2 (Round Robin Tie-Breaking):** If $\text{Priority}(A) == \text{Priority}(B)$, processes $A$ and $B$ execute in Round Robin using the time quantum of that queue level.
3. **Rule 3 (Top-Level Ingress):** Whenever a new process enters the system, it is placed into Queue 1 (the highest priority tier).
4. **Rule 4 (Dynamic Demotion):** If a process runs for its allotted time quantum in Queue $i$ without finishing, it is moved down one priority level to Queue $i+1$.
5. **Rule 5 (Priority Boost / Aging):** After a predefined time period $S$, all processes in the system are moved to Queue 1 and their quantum usage is reset to zero. This completely prevents starvation.

---

## 6. DETAILED CODE IMPLEMENTATION EXPLANATION

### 6.1 `js/mlfq.js` & `mlfq.c` (The Simulation Engine)

The simulation engine is implemented in both JavaScript (for the interactive graphical interface) and standard C (in `mlfq.c` for kernel-level laboratory demonstration). It maintains discrete integer time ticks $t \in [0, \text{MaxTime}]$ and executes the following algorithm at each tick:

```javascript
// Pseudocode of Discrete Time Step Execution
function simulateTick(currentTime):
    1. If PriorityBoostEnabled and currentTime > 0 and currentTime % BoostInterval == 0:
           Move all ready processes in Q2 and Q3 to Q1.
           Reset quantum used for all processes.
           Log priority boost event.

    2. For each process P with arrivalTime == currentTime:
           P.state = "READY"
           P.currentQueue = 0 (Queue 1)
           Enqueue P into Queue 1.
           Log arrival event.

    3. If CPU is running process P:
           Check if any process exists in a queue higher than P.currentQueue.
           If yes:
               Preempt P!
               P.state = "READY"
               Put P back to the head of its current queue.
               P = null (CPU freed).

    4. If CPU is idle:
           Find the highest non-empty queue (Q1 -> Q2 -> Q3).
           Dequeue head process into CPU.
           If process is running for the first time:
               P.startTime = currentTime
               P.responseTime = currentTime - P.arrivalTime

    5. Execute 1 CPU cycle for the active process (or log idle):
           P.remainingTime -= 1
           P.quantumUsedInCurrentQueue += 1
           Record Gantt slice.

    6. At tick completion (currentTime + 1):
           If P.remainingTime == 0:
               P.state = "COMPLETED"
               P.completionTime = currentTime + 1
               P.turnaroundTime = P.completionTime - P.arrivalTime
               P.waitingTime = P.turnaroundTime - P.burstTime
               Remove P from CPU.
           Else if P.quantumUsedInCurrentQueue >= Queue[P.currentQueue].timeQuantum:
               Demote P to next lower queue (or tail of lowest queue).
               P.quantumUsedInCurrentQueue = 0
               Remove P from CPU.
```

### 6.2 Preemption Mechanism
Preemption is strictly evaluated whenever a process arrives in Queue 1 while a process in Queue 2 or Queue 3 holds the CPU. Rather than allowing the lower-priority job to finish its remaining quantum, the engine preempts the running process immediately, preserving its remaining time slice for when it resumes later.

### 6.3 Metric Calculation Formulas

$$\text{Turnaround Time (TAT)}_i = \text{Completion Time (CT)}_i - \text{Arrival Time (AT)}_i$$

$$\text{Waiting Time (WT)}_i = \text{Turnaround Time (TAT)}_i - \text{Burst Time (BT)}_i$$

$$\text{Response Time (RT)}_i = \text{First Start Time (ST)}_i - \text{Arrival Time (AT)}_i$$

$$\text{Average TAT} = \frac{1}{N} \sum_{i=1}^N \text{TAT}_i$$

$$\text{Average WT} = \frac{1}{N} \sum_{i=1}^N \text{WT}_i$$

$$\text{CPU Utilization} = \left(\frac{\sum \text{Busy Time}}{\text{Total Simulation Time}}\right) \times 100\%$$

$$\text{Throughput} = \frac{N}{\text{Total Simulation Time}}$$

---

## 7. SAMPLE INPUT, STEP-BY-STEP TRACE, AND EXPECTED OUTPUT

### 7.1 Input Configuration
- **Queue 1**: Round Robin ($TQ = 2$)
- **Queue 2**: Round Robin ($TQ = 4$)
- **Queue 3**: FCFS
- **Priority Boost ($S$)**: Disabled (0)

| Process ID | Arrival Time | Burst Time |
| :---: | :---: | :---: |
| **P1** | 0 | 8 |
| **P2** | 1 | 4 |
| **P3** | 2 | 9 |
| **P4** | 3 | 2 |

### 7.2 Chronological Execution Trace
- **$t = 0$**: P1 arrives $\rightarrow$ enters Q1. Scheduled on CPU.
- **$t = 1$**: P2 arrives $\rightarrow$ enters Q1. P1 continues (quantum used = 1).
- **$t = 2$**: P1 finishes 2 units in Q1 $\rightarrow$ quantum exhausted! P1 demoted to Q2 (rem: 6). P3 arrives $\rightarrow$ enters Q1. P2 scheduled from Q1.
- **$t = 3$**: P4 arrives $\rightarrow$ enters Q1. P2 continues (quantum used = 1).
- **$t = 4$**: P2 finishes 2 units in Q1 $\rightarrow$ demoted to Q2 (rem: 2). P3 scheduled from Q1.
- **$t = 6$**: P3 finishes 2 units in Q1 $\rightarrow$ demoted to Q2 (rem: 7). P4 scheduled from Q1.
- **$t = 8$**: P4 finishes completely! (BT was 2). P4 exits the system ($CT = 8$). Q1 is now empty.
- **$t = 8$**: Scheduler inspects Q2: contains [P1, P2, P3]. P1 scheduled from Q2 with $TQ = 4$.
- **$t = 12$**: P1 runs 4 units in Q2 $\rightarrow$ quantum exhausted (rem: 2). Demoted to Q3 (FCFS). P2 scheduled from Q2.
- **$t = 14$**: P2 runs 2 units in Q2 and completes! ($CT = 14$). P3 scheduled from Q2 with $TQ = 4$.
- **$t = 18$**: P3 runs 4 units in Q2 $\rightarrow$ demoted to Q3 (rem: 3). Q2 is now empty.
- **$t = 18$**: Scheduler inspects Q3: contains [P1, P3]. P1 scheduled in FCFS.
- **$t = 20$**: P1 runs 2 units and completes! ($CT = 20$). P3 scheduled in FCFS.
- **$t = 23$**: P3 runs 3 units and completes! ($CT = 23$). All processes completed.

### 7.3 Output Performance Table

| Process ID | Arrival (AT) | Burst (BT) | Start (ST) | Completion (CT) | Turnaround (TAT) | Waiting (WT) | Response (RT) |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **P1** | 0 | 8 | 0 | 20 | 20 | 12 | 0 |
| **P2** | 1 | 4 | 2 | 14 | 13 | 9 | 1 |
| **P3** | 2 | 9 | 4 | 23 | 21 | 12 | 2 |
| **P4** | 3 | 2 | 6 | 8 | 5 | 3 | 3 |

### 7.4 Summary Metrics
- **Average Turnaround Time:** $\frac{20 + 13 + 21 + 5}{4} = \mathbf{14.75\text{ time units}}$
- **Average Waiting Time:** $\frac{12 + 9 + 12 + 3}{4} = \mathbf{9.00\text{ time units}}$
- **Average Response Time:** $\frac{0 + 1 + 2 + 3}{4} = \mathbf{1.50\text{ time units}}$
- **CPU Utilization:** $\frac{23}{23} \times 100 = \mathbf{100\%}$
- **Throughput:** $\frac{4}{23} = \mathbf{0.1739\text{ processes/unit time}}$

---

## 8. ADVANTAGES AND LIMITATIONS

### 8.1 Advantages of MLFQ
1. **Zero Prior Knowledge Required:** Unlike SJF/SRTF, MLFQ approximates optimal turnaround time without knowing process burst times in advance.
2. **Exceptional Responsiveness for Interactive Jobs:** Short jobs finish in Queue 1 in a single quantum, yielding sub-millisecond response times.
3. **High Throughput for Batch Processing:** Long jobs migrate to lower queues with larger time slices or FCFS, maximizing CPU throughput by reducing context-switch penalties.
4. **Adaptive Workload Tuning:** A process that switches from CPU-bound computation to I/O-bound interactive bursts is restored by priority boosting.
5. **Starvation Prevention:** Periodic priority boost guarantees that no job is starved indefinitely.

### 8.2 Limitations
1. **Configurational Complexity:** Finding optimal values for the number of queues, time quanta ($tq_1, tq_2$), and the boost interval ($S$) requires heuristic empirical tuning.
2. **Scheduling Overhead:** Maintaining multiple queue pointers, preemption checks, and aging timers increases OS kernel CPU overhead compared to a single FCFS queue.
3. **Gaming the Scheduler:** In naive implementations without cumulative CPU tracking, a process could deliberately issue an I/O request after 99% of its quantum to stay in Queue 1 indefinitely.

---

## 9. FUTURE ENHANCEMENTS

1. **Cumulative Time Allotment Accounting:** Implement anti-gaming rules (Rule 4b in OSTEP) where a process's total CPU consumption at a priority level is tracked across multiple I/O bursts before demotion occurs.
2. **I/O Burst Simulation:** Introduce simulated disk/network I/O blocks where processes transition into a `WAITING / BLOCKED` state and re-enter Queue 1 upon I/O completion.
3. **Multi-Core Scheduling:** Extend the single-core CPU widget to dual-core or quad-core symmetric multiprocessing (SMP) with per-core affinity.
4. **Export Simulation Reports:** Add one-click PDF and CSV export of performance tables and Gantt charts for laboratory report generation.

---

## 10. CONCLUSION

The Multilevel Feedback Queue (MLFQ) scheduling algorithm successfully resolves the fundamental dichotomy between interactive responsiveness and batch throughput in modern operating systems. By combining high-priority Round Robin tiers with a background First-Come First-Served tier, MLFQ dynamically learns process characteristics at runtime.

This project delivers a complete, interactive, and academically rigorous MLFQ CPU Scheduling Simulator. The application accurately demonstrates dynamic process demotion, immediate preemption, starvation prevention through priority boosting, and automated calculation of standard operating system metrics. Through its visual queues, step-by-step playback controls, live event logs, and Gantt chart generator, the simulator serves as an effective demonstration platform for academic evaluation and operating systems laboratory coursework.
