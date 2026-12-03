#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PROCESSES 64
#define MAX_GANTT 512
#define NUM_QUEUES 3

/* ----------------------------------------------------------------------------
 * DATA STRUCTURES
 * ---------------------------------------------------------------------------- */

typedef struct {
    char id[16];
    int arrival_time;
    int burst_time;
    int remaining_time;
    int current_queue;              /* 0 = Q1 (High), 1 = Q2 (Med), 2 = Q3 (Low) */
    int quantum_used_in_queue;
    int start_time;                 /* Time of first CPU allocation (-1 if not started) */
    int completion_time;
    int turnaround_time;
    int waiting_time;
    int response_time;
    bool is_completed;
} Process;

/* Queue structure for storing process indices */
typedef struct {
    int items[MAX_PROCESSES];
    int front;
    int rear;
    int count;
} Queue;

void init_queue(Queue *q) {
    q->front = 0;
    q->rear = -1;
    q->count = 0;
}

bool is_empty(const Queue *q) {
    return q->count == 0;
}

void enqueue(Queue *q, int process_idx) {
    if (q->count >= MAX_PROCESSES) return;
    q->rear = (q->rear + 1) % MAX_PROCESSES;
    q->items[q->rear] = process_idx;
    q->count++;
}

/* Push to the front of queue (used for preemption to preserve queue order) */
void enqueue_front(Queue *q, int process_idx) {
    if (q->count >= MAX_PROCESSES) return;
    q->front = (q->front - 1 + MAX_PROCESSES) % MAX_PROCESSES;
    q->items[q->front] = process_idx;
    q->count++;
}

int dequeue(Queue *q) {
    if (is_empty(q)) return -1;
    int item = q->items[q->front];
    q->front = (q->front + 1) % MAX_PROCESSES;
    q->count--;
    return item;
}

int peek(const Queue *q) {
    if (is_empty(q)) return -1;
    return q->items[q->front];
}

/* Gantt Chart segment representation */
typedef struct {
    char process_id[16];
    int queue_level;   /* 1, 2, 3 (or 0 for IDLE) */
    int start_time;
    int end_time;
    int duration;
    bool is_idle;
} GanttSegment;

/* ----------------------------------------------------------------------------
 * SIMULATION ENGINE
 * ---------------------------------------------------------------------------- */

typedef struct {
    int tq1;               /* Time Quantum for Queue 1 (default: 2) */
    int tq2;               /* Time Quantum for Queue 2 (default: 4) */
    int boost_interval;    /* Priority boost period S (0 = disabled) */
    bool verbose_logs;     /* Print step-by-step event logs */
} MLFQConfig;

void run_mlfq(Process processes[], int n, MLFQConfig config,
              GanttSegment gantt[], int *gantt_count, int *total_time) {
    Queue queues[NUM_QUEUES];
    for (int i = 0; i < NUM_QUEUES; i++) {
        init_queue(&queues[i]);
    }

    *gantt_count = 0;
    int completed = 0;
    int current_time = 0;
    int running_idx = -1;
    const int MAX_TIME_LIMIT = 5000;

    /* Initialize runtime process fields */
    for (int i = 0; i < n; i++) {
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].current_queue = 0;
        processes[i].quantum_used_in_queue = 0;
        processes[i].start_time = -1;
        processes[i].completion_time = 0;
        processes[i].turnaround_time = 0;
        processes[i].waiting_time = 0;
        processes[i].response_time = -1;
        processes[i].is_completed = false;
    }

    if (config.verbose_logs) {
        printf("\n============================================================\n");
        printf("               MLFQ EXECUTION EVENT LOG                     \n");
        printf("============================================================\n");
    }

    while (completed < n && current_time < MAX_TIME_LIMIT) {

        /* 1. Priority Boost / Aging Check */
        if (config.boost_interval > 0 && current_time > 0 && current_time % config.boost_interval == 0) {
            bool boosted_any = false;
            for (int q = 1; q < NUM_QUEUES; q++) {
                while (!is_empty(&queues[q])) {
                    int p_idx = dequeue(&queues[q]);
                    processes[p_idx].current_queue = 0;
                    processes[p_idx].quantum_used_in_queue = 0;
                    enqueue(&queues[0], p_idx);
                    boosted_any = true;
                }
            }
            if (running_idx != -1 && processes[running_idx].current_queue > 0) {
                processes[running_idx].current_queue = 0;
                processes[running_idx].quantum_used_in_queue = 0;
                boosted_any = true;
            }
            if (boosted_any && config.verbose_logs) {
                printf("[t=%2d] [BOOST] Priority Boost triggered (S=%d): All waiting processes elevated to Queue 1.\n",
                       current_time, config.boost_interval);
            }
        }

        /* 2. Process Arrivals */
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival_time == current_time) {
                processes[i].current_queue = 0; /* All new arrivals enter Queue 1 */
                processes[i].quantum_used_in_queue = 0;
                enqueue(&queues[0], i);
                if (config.verbose_logs) {
                    printf("[t=%2d] [ARRIVE] Process %-3s arrived (Burst: %d) -> Entered Queue 1.\n",
                           current_time, processes[i].id, processes[i].burst_time);
                }
            }
        }

        /* 3. Preemption Check: Is there a process in a higher queue than the currently running one? */
        if (running_idx != -1) {
            int highest_ready_q = -1;
            for (int q = 0; q < NUM_QUEUES; q++) {
                if (!is_empty(&queues[q])) {
                    highest_ready_q = q;
                    break;
                }
            }
            if (highest_ready_q != -1 && highest_ready_q < processes[running_idx].current_queue) {
                if (config.verbose_logs) {
                    printf("[t=%2d] [PREEMPT] Process %-3s in Queue %d PREEMPTS Process %-3s (Queue %d).\n",
                           current_time, processes[peek(&queues[highest_ready_q])].id, highest_ready_q + 1,
                           processes[running_idx].id, processes[running_idx].current_queue + 1);
                }
                /* Put running process back at the HEAD of its current queue */
                enqueue_front(&queues[processes[running_idx].current_queue], running_idx);
                running_idx = -1;
            }
        }

        /* 4. Dispatcher: Select process from highest non-empty queue */
        if (running_idx == -1) {
            for (int q = 0; q < NUM_QUEUES; q++) {
                if (!is_empty(&queues[q])) {
                    running_idx = dequeue(&queues[q]);
                    /* Record response time upon first CPU allocation */
                    if (processes[running_idx].start_time == -1) {
                        processes[running_idx].start_time = current_time;
                        processes[running_idx].response_time = current_time - processes[running_idx].arrival_time;
                        if (config.verbose_logs) {
                            printf("[t=%2d] [FIRST-START] Process %-3s allocated CPU for the first time (RT: %d).\n",
                                   current_time, processes[running_idx].id, processes[running_idx].response_time);
                        }
                    }
                    break;
                }
            }
        }

        /* 5. CPU Execution (1 Time Unit) */
        if (running_idx != -1) {
            Process *p = &processes[running_idx];
            int q_lvl = p->current_queue + 1;

            /* Record in Gantt Chart */
            if (*gantt_count > 0 &&
                !gantt[*gantt_count - 1].is_idle &&
                strcmp(gantt[*gantt_count - 1].process_id, p->id) == 0 &&
                gantt[*gantt_count - 1].queue_level == q_lvl &&
                gantt[*gantt_count - 1].end_time == current_time) {
                gantt[*gantt_count - 1].end_time++;
                gantt[*gantt_count - 1].duration++;
            } else {
                GanttSegment *seg = &gantt[*gantt_count];
                strcpy(seg->process_id, p->id);
                seg->queue_level = q_lvl;
                seg->start_time = current_time;
                seg->end_time = current_time + 1;
                seg->duration = 1;
                seg->is_idle = false;
                (*gantt_count)++;
            }

            p->remaining_time--;
            p->quantum_used_in_queue++;
            current_time++;

            /* 6. Post-execution Check at (current_time) */
            if (p->remaining_time == 0) {
                /* Process finished */
                p->is_completed = true;
                p->completion_time = current_time;
                p->turnaround_time = p->completion_time - p->arrival_time;
                p->waiting_time = p->turnaround_time - p->burst_time;
                completed++;

                if (config.verbose_logs) {
                    printf("[t=%2d] [COMPLETED] Process %-3s finished execution! (TAT: %d, WT: %d).\n",
                           current_time, p->id, p->turnaround_time, p->waiting_time);
                }
                running_idx = -1;
            } else {
                /* Check if quantum in current queue expired */
                int current_q = p->current_queue;
                bool quantum_expired = false;

                if (current_q == 0 && p->quantum_used_in_queue >= config.tq1) {
                    quantum_expired = true;
                } else if (current_q == 1 && p->quantum_used_in_queue >= config.tq2) {
                    quantum_expired = true;
                }

                if (quantum_expired) {
                    if (current_q < NUM_QUEUES - 1) {
                        /* Demote to next lower priority queue */
                        p->current_queue++;
                        p->quantum_used_in_queue = 0;
                        enqueue(&queues[p->current_queue], running_idx);
                        if (config.verbose_logs) {
                            printf("[t=%2d] [DEMOTE] Process %-3s exhausted quantum in Queue %d -> Demoted to Queue %d (Rem: %d).\n",
                                   current_time, p->id, current_q + 1, p->current_queue + 1, p->remaining_time);
                        }
                    } else {
                        /* Already in lowest queue (FCFS) */
                        p->quantum_used_in_queue = 0;
                        enqueue(&queues[current_q], running_idx);
                    }
                    running_idx = -1;
                }
            }
        } else {
            /* CPU is IDLE */
            if (*gantt_count > 0 && gantt[*gantt_count - 1].is_idle &&
                gantt[*gantt_count - 1].end_time == current_time) {
                gantt[*gantt_count - 1].end_time++;
                gantt[*gantt_count - 1].duration++;
            } else {
                GanttSegment *seg = &gantt[*gantt_count];
                strcpy(seg->process_id, "IDLE");
                seg->queue_level = 0;
                seg->start_time = current_time;
                seg->end_time = current_time + 1;
                seg->duration = 1;
                seg->is_idle = true;
                (*gantt_count)++;
            }
            current_time++;
        }
    }

    *total_time = current_time;
}

/* ----------------------------------------------------------------------------
 * OUTPUT VISUALIZATION: ASCII GANTT CHART & PERFORMANCE REPORT
 * ---------------------------------------------------------------------------- */

void print_gantt_chart(const GanttSegment gantt[], int gantt_count) {
    printf("\n============================================================\n");
    printf("                  CPU EXECUTION GANTT CHART                 \n");
    printf("============================================================\n\n");

    /* 1. Top Border */
    printf(" ");
    for (int i = 0; i < gantt_count; i++) {
        for (int j = 0; j < gantt[i].duration * 3 + 4; j++) printf("-");
        printf(" ");
    }
    printf("\n");

    /* 2. Process Identification and Queue Level */
    printf("|");
    for (int i = 0; i < gantt_count; i++) {
        if (gantt[i].is_idle) {
            printf(" IDLE");
            for (int j = 0; j < gantt[i].duration * 3 - 1; j++) printf(" ");
        } else {
            char label[32];
            snprintf(label, sizeof(label), "%s(Q%d)", gantt[i].process_id, gantt[i].queue_level);
            int pad = gantt[i].duration * 3 + 4 - (int)strlen(label);
            int left_pad = pad / 2;
            int right_pad = pad - left_pad;
            for (int j = 0; j < left_pad; j++) printf(" ");
            printf("%s", label);
            for (int j = 0; j < right_pad; j++) printf(" ");
        }
        printf("|");
    }
    printf("\n");

    /* 3. Bottom Border */
    printf(" ");
    for (int i = 0; i < gantt_count; i++) {
        for (int j = 0; j < gantt[i].duration * 3 + 4; j++) printf("-");
        printf(" ");
    }
    printf("\n");

    /* 4. Timeline Timestamps */
    printf("%-2d", gantt[0].start_time);
    for (int i = 0; i < gantt_count; i++) {
        for (int j = 0; j < gantt[i].duration * 3 + 3; j++) printf(" ");
        printf("%-2d", gantt[i].end_time);
    }
    printf("\n\n");
}

void print_performance_table(const Process processes[], int n,
                             const GanttSegment gantt[], int gantt_count, int total_time) {
    int total_tat = 0;
    int total_wt = 0;
    int total_rt = 0;
    int total_busy_time = 0;

    for (int i = 0; i < gantt_count; i++) {
        if (!gantt[i].is_idle) {
            total_busy_time += gantt[i].duration;
        }
    }

    printf("========================================================================================\n");
    printf("                              PERFORMANCE METRICS TABLE                                 \n");
    printf("========================================================================================\n");
    printf("| PID  | Arrival (AT) | Burst (BT) | Start (ST) | Completion (CT) | TAT  |  WT  |  RT  |\n");
    printf("+------+--------------+------------+------------+-----------------+------+------+------+\n");

    for (int i = 0; i < n; i++) {
        printf("| %-4s |      %2d      |     %2d     |     %2d     |       %2d        |  %2d  |  %2d  |  %2d  |\n",
               processes[i].id,
               processes[i].arrival_time,
               processes[i].burst_time,
               processes[i].start_time,
               processes[i].completion_time,
               processes[i].turnaround_time,
               processes[i].waiting_time,
               processes[i].response_time);

        total_tat += processes[i].turnaround_time;
        total_wt += processes[i].waiting_time;
        total_rt += processes[i].response_time;
    }
    printf("========================================================================================\n\n");

    double avg_tat = (double)total_tat / n;
    double avg_wt  = (double)total_wt / n;
    double avg_rt  = (double)total_rt / n;
    double cpu_utilization = total_time > 0 ? ((double)total_busy_time / total_time) * 100.0 : 0.0;
    double throughput = total_time > 0 ? (double)n / total_time : 0.0;

    printf("============================================================\n");
    printf("                 SUMMARY EVALUATION METRICS                 \n");
    printf("============================================================\n");
    printf("  * Average Turnaround Time (TAT) : %.2f time units\n", avg_tat);
    printf("  * Average Waiting Time (WT)    : %.2f time units\n", avg_wt);
    printf("  * Average Response Time (RT)   : %.2f time units\n", avg_rt);
    printf("  * CPU Utilization              : %.2f %%\n", cpu_utilization);
    printf("  * Throughput                   : %.4f processes / time unit\n", throughput);
    printf("  * Total Simulation Time        : %d time units\n", total_time);
    printf("  * Total CPU Busy Time          : %d time units\n", total_busy_time);
    printf("  * Total CPU Idle Time          : %d time units\n", total_time - total_busy_time);
    printf("============================================================\n\n");
}

/* ----------------------------------------------------------------------------
 * MAIN INTERACTIVE CLI
 * ---------------------------------------------------------------------------- */

int main(void) {
    Process processes[MAX_PROCESSES];
    GanttSegment gantt[MAX_GANTT];
    int n = 0;
    int gantt_count = 0;
    int total_time = 0;

    MLFQConfig config = {
        .tq1 = 2,
        .tq2 = 4,
        .boost_interval = 0,
        .verbose_logs = true
    };

    printf("\n************************************************************\n");
    printf("*            MULTILEVEL FEEDBACK QUEUE (MLFQ)              *\n");
    printf("*             CPU SCHEDULING ALGORITHM SIMULATOR           *\n");
    printf("*       B.Tech Computer Science - Operating Systems        *\n");
    printf("************************************************************\n");

    printf("\nChoose Process Input Mode:\n");
    printf("  [1] Load Default Academic Sample (P1, P2, P3, P4)\n");
    printf("  [2] Enter Custom Processes Manually\n");
    printf("  [3] Preemption Demonstration Testcase\n");
    printf("  [4] Starvation with Priority Boost (Aging) Testcase\n");
    printf("Select choice (1-4): ");

    int choice = 1;
    if (scanf("%d", &choice) != 1) choice = 1;

    switch (choice) {
        case 2: {
            printf("\nEnter number of processes (1 to %d): ", MAX_PROCESSES);
            if (scanf("%d", &n) != 1 || n < 1) n = 4;
            for (int i = 0; i < n; i++) {
                snprintf(processes[i].id, sizeof(processes[i].id), "P%d", i + 1);
                printf("  -> Process %s Arrival Time: ", processes[i].id);
                scanf("%d", &processes[i].arrival_time);
                printf("  -> Process %s Burst Time  : ", processes[i].id);
                scanf("%d", &processes[i].burst_time);
            }
            break;
        }
        case 3: {
            /* Preemption demo: P1 (batch) running in Q2, P2 arrives in Q1 */
            n = 3;
            strcpy(processes[0].id, "P1"); processes[0].arrival_time = 0; processes[0].burst_time = 10;
            strcpy(processes[1].id, "P2"); processes[1].arrival_time = 3; processes[1].burst_time = 3;
            strcpy(processes[2].id, "P3"); processes[2].arrival_time = 5; processes[2].burst_time = 2;
            printf("\nLoaded Scenario: Higher-Priority Preemption Demo (3 processes).\n");
            break;
        }
        case 4: {
            /* Starvation demo: Long P1 in Q3, short jobs arrive periodically */
            n = 5;
            config.boost_interval = 16;
            strcpy(processes[0].id, "P1"); processes[0].arrival_time = 0; processes[0].burst_time = 18;
            strcpy(processes[1].id, "P2"); processes[1].arrival_time = 4; processes[1].burst_time = 2;
            strcpy(processes[2].id, "P3"); processes[2].arrival_time = 7; processes[2].burst_time = 2;
            strcpy(processes[3].id, "P4"); processes[3].arrival_time = 10; processes[3].burst_time = 2;
            strcpy(processes[4].id, "P5"); processes[4].arrival_time = 13; processes[4].burst_time = 2;
            printf("\nLoaded Scenario: Starvation Prevention with Priority Boost (S = 16).\n");
            break;
        }
        case 1:
        default: {
            /* Classic 4-process workload */
            n = 4;
            strcpy(processes[0].id, "P1"); processes[0].arrival_time = 0; processes[0].burst_time = 8;
            strcpy(processes[1].id, "P2"); processes[1].arrival_time = 1; processes[1].burst_time = 4;
            strcpy(processes[2].id, "P3"); processes[2].arrival_time = 2; processes[2].burst_time = 9;
            strcpy(processes[3].id, "P4"); processes[3].arrival_time = 3; processes[3].burst_time = 2;
            printf("\nLoaded Scenario: Classic Academic Workload (P1 to P4).\n");
            break;
        }
    }

    printf("\nQueue Configuration:\n");
    printf("  Queue 1: Round Robin (Time Quantum = %d)\n", config.tq1);
    printf("  Queue 2: Round Robin (Time Quantum = %d)\n", config.tq2);
    printf("  Queue 3: First-Come, First-Served (FCFS)\n");
    if (config.boost_interval > 0) {
        printf("  Priority Boost Interval (Aging): S = %d time units\n", config.boost_interval);
    } else {
        printf("  Priority Boost Interval (Aging): Disabled (0)\n");
    }

    /* Execute MLFQ */
    run_mlfq(processes, n, config, gantt, &gantt_count, &total_time);

    /* Render ASCII Gantt Chart */
    print_gantt_chart(gantt, gantt_count);

    /* Render Performance Metrics Table */
    print_performance_table(processes, n, gantt, gantt_count, total_time);

    return 0;
}
