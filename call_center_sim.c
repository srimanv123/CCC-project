#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define SIMULATION_TIME 600.0  // Total simulation time in minutes (e.g., 10 hours)
#define NUM_AGENTS 3         // Number of available agents (servers)

// --- STATISTICAL PARAMETERS ---
#define MIN_INTER_ARRIVAL_TIME 1.0
#define MAX_INTER_ARRIVAL_TIME 4.0
#define MIN_SERVICE_TIME 5.0
#define MAX_SERVICE_TIME 10.0

// --- QUEUE STRUCTURE (Linked List Implementation) ---

typedef struct Node {
    double arrival_time;
    struct Node* next;
} Node;

typedef struct Queue {
    Node *front;
    Node *rear;
    int size;
} Queue;

typedef struct CallCenterSimulation {
    Queue call_queue;
    double agent_busy_until[NUM_AGENTS];
    int served_calls;
    double total_wait_time;
    int dropped_calls;
    double current_time;
    double next_arrival_time;
} CallCenterSimulation;

// --- QUEUE FUNCTIONS ---
void initQueue(Queue *q) {
    q->front = NULL;
    q->rear = NULL;
    q->size = 0;
}

int isEmpty(Queue *q) {
    return (q->front == NULL);
}

void enqueue(Queue *q, double arrival_time) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        perror("Error: Memory allocation failed for queue node");
        exit(EXIT_FAILURE);
    }
    newNode->arrival_time = arrival_time;
    newNode->next = NULL;

    if (isEmpty(q)) {
        q->front = newNode;
        q->rear = newNode;
    } else {
        q->rear->next = newNode;
        q->rear = newNode;
    }
    q->size++;
}

double dequeue(Queue *q) {
    if (isEmpty(q)) {
        return -1.0; // sentinel
    }
    Node *temp = q->front;
    double arrival_time = temp->arrival_time;
    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    free(temp);
    q->size--;
    return arrival_time;
}

// --- HELPERS ---
double generate_uniform_time(double min_val, double max_val) {
    double range = max_val - min_val;
    return min_val + (range * (double)rand() / (double)RAND_MAX);
}

// Return index of an agent that is free right now (busy_until <= current_time).
// If none free, return -1.
int find_free_agent_index(CallCenterSimulation *sim) {
    for (int i = 0; i < NUM_AGENTS; i++) {
        if (sim->agent_busy_until[i] <= sim->current_time) {
            return i;
        }
    }
    return -1;
}

// Find the earliest departure time strictly greater than current_time.
// If no such departure exists, return HUGE_VAL so arrivals drive the next event.
double find_next_departure_time(CallCenterSimulation *sim) {
    double next_time = HUGE_VAL;
    for (int i = 0; i < NUM_AGENTS; i++) {
        double t = sim->agent_busy_until[i];
        if (t > sim->current_time && t < next_time) {
            next_time = t;
        }
    }
    return next_time;
}

// --- EVENT HANDLERS ---
void handle_arrival(CallCenterSimulation *sim) {
    double arrival_time = sim->current_time;
    enqueue(&sim->call_queue, arrival_time);
    sim->next_arrival_time = sim->current_time + generate_uniform_time(MIN_INTER_ARRIVAL_TIME, MAX_INTER_ARRIVAL_TIME);
    // Note: service start is handled in main loop after arrivals are processed
}

void handle_service(CallCenterSimulation *sim) {
    if (isEmpty(&sim->call_queue)) {
        return;
    }

    int agent_index = find_free_agent_index(sim);
    if (agent_index == -1) return;

    double customer_arrival_time = dequeue(&sim->call_queue);
    if (customer_arrival_time < 0) return;

    double wait_time = sim->current_time - customer_arrival_time;
    if (wait_time < 0) wait_time = 0; // safety
    sim->total_wait_time += wait_time;
    sim->served_calls++;

    double service_duration = generate_uniform_time(MIN_SERVICE_TIME, MAX_SERVICE_TIME);
    sim->agent_busy_until[agent_index] = sim->current_time + service_duration;
}

// --- MAIN SIMULATION LOGIC ---
void runSimulation(CallCenterSimulation *sim) {
    printf("--- Call Center Simulation Setup ---\n");
    printf("Agents: %d | Duration: %.0f minutes\n", NUM_AGENTS, SIMULATION_TIME);
    printf("--------------------------------------\n");

    while (sim->current_time < SIMULATION_TIME) {
        double next_departure_time = find_next_departure_time(sim);
        double next_event_time = fmin(sim->next_arrival_time, next_departure_time);

        // If both are HUGE_VAL (shouldn't happen since arrivals are scheduled), break
        if (!isfinite(next_event_time) || next_event_time > SIMULATION_TIME) {
            // Advance to end and finish
            sim->current_time = SIMULATION_TIME;
            break;
        }

        // Advance time to next event
        sim->current_time = next_event_time;

        // If an arrival happens now (allow tiny epsilon)
        if (fabs(sim->current_time - sim->next_arrival_time) < 1e-9) {
            handle_arrival(sim);
        }

        // After processing arrival(s) at this time, try to start service on free agents
        // Loop until no free agent or queue empty
        while (find_free_agent_index(sim) != -1 && !isEmpty(&sim->call_queue)) {
            handle_service(sim);
        }
    }

    sim->dropped_calls = sim->call_queue.size;
}

void printResults(CallCenterSimulation *sim) {
    double avg_wait = 0.0;
    if (sim->served_calls > 0) {
        avg_wait = sim->total_wait_time / sim->served_calls;
    }

    int total_calls_generated = sim->served_calls + sim->dropped_calls;

    printf("\n--- Simulation Complete ---\n");
    printf("Total time simulated: %.0f minutes\n", SIMULATION_TIME);
    printf("Total customers generated: %d\n", total_calls_generated);
    printf("Customers served: %d\n", sim->served_calls);
    printf("Customers in queue (dropped): %d\n", sim->dropped_calls);
    printf("Total wait time: %.2f minutes\n", sim->total_wait_time);
    printf("\n* Average wait time for served customers: %.2f minutes\n", avg_wait);

    if (avg_wait > 5.0) {
        printf("\nRecommendation: The average wait time is high. Consider increasing the number of agents or reducing the service time.\n");
    } else {
        printf("\nResult: The average wait time is acceptable for the current traffic load.\n");
    }
}

int main() {
    srand((unsigned int)time(NULL));

    CallCenterSimulation sim;
    initQueue(&sim.call_queue);
    sim.served_calls = 0;
    sim.total_wait_time = 0.0;
    sim.dropped_calls = 0;
    sim.current_time = 0.0;

    for (int i = 0; i < NUM_AGENTS; i++) {
        sim.agent_busy_until[i] = 0.0; // agents free at time 0
    }

    sim.next_arrival_time = generate_uniform_time(MIN_INTER_ARRIVAL_TIME, MAX_INTER_ARRIVAL_TIME);

    runSimulation(&sim);
    printResults(&sim);

    // cleanup
    while (!isEmpty(&sim.call_queue)) dequeue(&sim.call_queue);

    return 0;
}
