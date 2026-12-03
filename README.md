# MLFQ CPU SCHEDULER
### Multilevel Feedback Queue CPU Scheduling Simulator & Performance Analyzer
**Operating Systems End-Semester B.Tech Computer Science & Engineering Project**

---

## 📌 Project Overview

The **MLFQ CPU Scheduler** is a web-based, interactive Operating Systems simulation application designed to demonstrate the operation of the **Multilevel Feedback Queue (MLFQ)** CPU scheduling algorithm. 

MLFQ is one of the most widely used scheduling paradigms in modern general-purpose operating systems (including UNIX, Windows NT, and macOS) because it achieves an optimal balance between low turnaround time for batch processes and minimal response time for interactive processes—without needing advance knowledge of process burst times.

---

## 🚀 Key Features

1. **Dynamic 3-Tier Priority Queues**:
   - **Queue 1 (Highest Priority)**: Round Robin with configurable Time Quantum ($tq_1$, default = 2).
   - **Queue 2 (Medium Priority)**: Round Robin with configurable Time Quantum ($tq_2$, default = 4).
   - **Queue 3 (Lowest Priority)**: First-Come, First-Served (FCFS) for compute-intensive batch jobs.
2. **Immediate Preemption**:
   - If a new process arrives in a higher-priority queue while a process is running from a lower queue, the CPU immediately preempts the running process and places it back at the head of its queue with its remaining slice.
3. **Dynamic Feedback & Demotion**:
   - If a process uses up its time slice in its current queue without completing, it is automatically demoted to the next lower-priority queue.
4. **Starvation Defense (Aging / Priority Boost)**:
   - Configurable boost interval ($S$). At every $S$ time units, all ready processes from lower queues are elevated back to Queue 1 to prevent starvation and accommodate jobs that change from CPU-bound to interactive.
5. **Interactive Step-by-Step Playback Controls**:
   - **Play / Pause** toggle.
   - **Step Forward ($t+1$)** and **Step Backward ($t-1$)** to trace execution tick-by-tick.
   - **Reset ($t=0$)** and **Jump to Completion**.
   - **Adjustable Speed Slider** (0.5x, 1x, 2x, 5x).
6. **Live Visual Representation**:
   - Dynamic process pills showing remaining burst and current state.
   - Active CPU Core widget displaying running process, remaining time, and quantum meter.
   - Live event log terminal reporting arrivals, preemption, demotion, boosting, and completion.
   - Completed processes tray.
7. **Accurate Gantt Chart**:
   - Automatically rendered timeline matching exact CPU allocation, with process IDs, execution duration, and queue level tags (e.g., `P1 Q1 (2t)`).
   - Accurate representation of idle CPU periods.
8. **Comprehensive Performance Analysis**:
   - Completion Time (CT), Turnaround Time (TAT), Waiting Time (WT), and Response Time (RT).
   - Summary statistics: Average TAT, Average WT, Average RT, CPU Utilization (%), and Throughput.
9. **5 Built-In Educational Demonstration Scenarios**:
   - Classic Academic Demo (4 jobs).
   - Higher-Priority Preemption Demo.
   - Starvation & Priority Boost Demo.
   - Interactive vs Batch Workload Demo.
   - Silberschatz Textbook Example.
10. **Interactive "Learn MLFQ" Theory & Viva Voce Guide**:
    - Explains all 10 core OS concepts in simple language.
    - Includes step-by-step trace walkthrough and Viva Voce questions & answers.

---

## 📁 Project Folder Structure

```
c:\Users\Eesha\OneDrive\Desktop\OS PROJECT\
│
├── index.html               # Main dashboard, UI markup & simulation views
├── mlfq.c                   # Complete standalone C implementation of MLFQ
├── README.md                # Quickstart guide, architecture & features
├── PROJECT_REPORT.md        # Formal academic end-semester project report
│
├── css/
│   └── style.css            # Responsive, modern dashboard theme (Dark & Light)
│
├── js/
│   ├── mlfq.js              # Pure discrete MLFQ scheduling engine & metrics
│   ├── samples.js           # 5 pre-configured educational demonstration scenarios
│   ├── learn.js             # 10 core OS concepts, walkthroughs & theory
│   └── ui.js                # DOM orchestration, playback timer, Gantt chart
│
└── assets/                  # Icons and static resources
```

---

## 💻 How to Run the Application Locally

The project requires **no server setup, no database, and no dependencies**. It is built using pure modern HTML5, CSS3, and ES6 JavaScript.

### Method 1: Direct File Launch (Easiest)
1. Open the project folder: `c:\Users\Eesha\OneDrive\Desktop\OS PROJECT`
2. Double-click **`index.html`** or right-click and choose **Open With -> Microsoft Edge / Google Chrome / Mozilla Firefox / Brave**.
3. The simulator will load instantly in your browser!

### Method 2: Local HTTP Server (Optional)
If you prefer running through a local web server:
- Using Python (if available):
  ```bash
  python -m http.server 8000
  ```
  Then open `http://localhost:8000` in your browser.
- Using VS Code: Right-click `index.html` and click **"Open with Live Server"**.

### Method 3: Compiling & Running the C Source File (`mlfq.c`)
If your faculty specifically requests the C implementation:
1. **Using GCC (MinGW / Linux / macOS)**:
   ```bash
   gcc mlfq.c -o mlfq
   ./mlfq
   ```
2. **Using Online C Compilers (e.g. OnlineGDB / Programiz)**:
   - Copy the contents of `mlfq.c`.
   - Paste into [OnlineGDB C Compiler](https://www.onlinegdb.com/online_c_compiler).
   - Click **Run**.
3. **Using Dev-C++ / Code::Blocks / Visual Studio**:
   - Create a new C Console Application.
   - Add `mlfq.c` to the project and click **Build & Run (F11 / F9)**.

---

## 🧪 Sample Demonstration Workload & Expected Output

### Input Workload:
- **Queue 1**: Round Robin ($TQ = 2$)
- **Queue 2**: Round Robin ($TQ = 4$)
- **Queue 3**: FCFS

| Process ID | Arrival Time (AT) | Burst Time (BT) |
| :---: | :---: | :---: |
| **P1** | 0 | 8 |
| **P2** | 1 | 4 |
| **P3** | 2 | 9 |
| **P4** | 3 | 2 |

### Expected Gantt Sequence:
```
[P1 (Q1: 0-2)] -> [P2 (Q1: 2-4)] -> [P4 (Q1: 4-6)] -> [P3 (Q1: 6-8)] -> [P1 (Q2: 8-12)] -> [P2 (Q2: 12-14)] -> [P3 (Q2: 14-18)] -> [P1 (Q3: 18-20)] -> [P3 (Q3: 20-23)]
```

### Calculated Metrics:
- **P1**: CT = 20, TAT = 20, WT = 12, RT = 0
- **P2**: CT = 14, TAT = 13, WT = 9, RT = 1
- **P3**: CT = 23, TAT = 21, WT = 12, RT = 4
- **P4**: CT = 6, TAT = 3, WT = 1, RT = 1
- **Average Turnaround Time (TAT)**: $14.25\text{ ms}$
- **Average Waiting Time (WT)**: $8.50\text{ ms}$
- **Average Response Time (RT)**: $1.50\text{ ms}$
- **CPU Utilization**: $100\%$ (Zero idle periods)
- **Throughput**: $4 / 23 = 0.1739\text{ processes/time unit}$

---

## 📐 Formulas Applied

1. **Turnaround Time ($TAT$)**:
   $$\text{TAT} = \text{Completion Time (CT)} - \text{Arrival Time (AT)}$$
2. **Waiting Time ($WT$)**:
   $$\text{WT} = \text{Turnaround Time (TAT)} - \text{Burst Time (BT)}$$
3. **Response Time ($RT$)**:
   $$\text{RT} = \text{First CPU Start Time (ST)} - \text{Arrival Time (AT)}$$
4. **CPU Utilization ($\%$)**:
   $$\text{CPU Utilization} = \left(\frac{\text{Total CPU Busy Time}}{\text{Total Simulation Time}}\right) \times 100$$
5. **Throughput**:
   $$\text{Throughput} = \frac{\text{Completed Processes}}{\text{Total Simulation Time}}$$

---

## 👥 Student & Course Details

- **Degree**: Bachelor of Technology (B.Tech)
- **Branch**: Computer Science & Engineering (CSE)
- **Subject**: Operating Systems (CS-302 / PCC-CS)
- **Project Topic**: CPU Scheduling Algorithm for Implementing Multilevel Feedback Queue (MLFQ)
