
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 100

// PROCESS STRUCTURE (PCB)
typedef struct PCB
{
    int pid;
    char name[50];
    int burst;
    int io_start;
    int io_duration;
    int cpu_done;
    int io_left, io_done;
    int completion;
    int killed;
    struct PCB *hash_next;
} PCB;

// QUEUE NODE
typedef struct Node
{
    PCB *p;
    struct Node *next;
} Node;

// QUEUE STRUCTURE
typedef struct
{
    Node *front;
    Node *rear;
} Queue;

// KILL EVENT
typedef struct
{
    int pid;
    int time;
    int done;
} Kill;

PCB *hash[SIZE] = {NULL};

Queue ready = {NULL, NULL};
Queue waiting = {NULL, NULL};
Queue terminated = {NULL, NULL};

Kill kills[SIZE];
int nk = 0, total = 0;


int hash_function(int pid)
{
    return pid % SIZE;
}

void insert(PCB *p)
{
    int i = hash_function(p->pid);

    p->hash_next = hash[i];
    hash[i] = p;
}

PCB *search(int pid)
{
    int i = hash_function(pid);
    PCB *temp = hash[i];

    while (temp != NULL)
    {
        if (temp->pid == pid)
            return temp;

        temp = temp->hash_next;
    }

    return NULL;
}

void enqueue(Queue *q, PCB *p)
{
    Node *n = malloc(sizeof(Node));

    n->p = p;
    n->next = NULL;

    if (q->rear == NULL)
        q->front = q->rear = n;
    else
    {
        q->rear->next = n;
        q->rear = n;
    }
}

PCB *dequeue(Queue *q)
{
    if (q->front == NULL)
        return NULL;

    Node *temp = q->front;
    PCB *p = temp->p;

    q->front = q->front->next;

    if (q->front == NULL)
        q->rear = NULL;

    free(temp);
    return p;
}

void remove_process(Queue *q, int pid)
{
    Node *temp = q->front, *prev = NULL;

    while (temp != NULL)
    {
        if (temp->p->pid == pid)
        {

            if (prev == NULL)
                q->front = temp->next;
            else
                prev->next = temp->next;

            if (temp == q->rear)
                q->rear = prev;

            free(temp);
            return;
        }

        prev = temp;
        temp = temp->next;
    }
}

void handle_kill(int tick, PCB **running)
{

    for (int i = 0; i < nk; i++)
    {

        if (kills[i].time == tick && !kills[i].done)
        {

            kills[i].done = 1;

            PCB *p = search(kills[i].pid);

            if (p != NULL && p->completion == -1)
            {

                if (*running != NULL &&
                    (*running)->pid == p->pid)
                    *running = NULL;

                remove_process(&ready, p->pid);
                remove_process(&waiting, p->pid);

                p->killed = 1;
                p->completion = tick;

                enqueue(&terminated, p);

                printf("Tick %d: %s KILLED\n",
                       tick, p->name);
            }
        }
    }
}

void update_io()
{

    Node *temp = waiting.front;
    Node *prev = NULL;

    while (temp != NULL)
    {

        PCB *p = temp->p;

        p->io_left--;
        p->io_done++;

        if (p->io_left == 0)
        {

            Node *del = temp;

            if (prev == NULL)
                waiting.front = temp->next;
            else
                prev->next = temp->next;

            if (temp == waiting.rear)
                waiting.rear = prev;

            temp = temp->next;
            free(del);

            enqueue(&ready, p);

            printf("%s completed I/O -> READY\n",
                   p->name);
        }
        else
        {
            prev = temp;
            temp = temp->next;
        }
    }
}

void scheduler()
{

    int tick = 0;
    int finished = 0;
    PCB *running = NULL;

    while (finished < total)
    {

        handle_kill(tick, &running);
        if (running == NULL)
            running = dequeue(&ready);

        if (running != NULL)
            running->cpu_done++;

        update_io();

        if (running != NULL)
        {

            if (running->cpu_done >= running->burst)
            {

                running->completion = tick + 1;

                enqueue(&terminated, running);

                printf("%s TERMINATED\n",
                       running->name);

                running = NULL;
            }

            else if (!running->io_done &&
                     running->io_duration > 0 &&
                     running->cpu_done == running->io_start)
            {

                running->io_left = running->io_duration;

                enqueue(&waiting, running);

                printf("%s -> WAITING\n",
                       running->name);

                running = NULL;
            }
        }

        tick++;

        finished = 0;

        Node *temp = terminated.front;

        while (temp != NULL)
        {
            finished++;
            temp = temp->next;
        }
    }
}

void display()
{

    printf("\nPID\tNAME\tCPU\tIO\tTURN\tWAIT\tSTATUS\n");

    while (terminated.front != NULL)
    {

        PCB *p = dequeue(&terminated);

        int turn = p->completion;
        int wait = turn - p->cpu_done - p->io_done;

        printf("%d\t%s\t%d\t%d\t%d\t%d\t",p->pid, p->name, p->burst,p->io_duration, turn, wait);

        if (p->killed)
            printf("KILLED at %d\n", p->completion);
        else
            printf("OK\n");

        free(p);
    }
}

int main()
{

    char line[200];

    printf("Enter process details:\n");
    printf("name pid burst io_start io_duration\n");
    printf("Enter KILL pid time for kill events.\n");
    printf("Press Ctrl+D (Linux) or Ctrl+Z (Windows) to finish.\n\n");

    while (fgets(line, sizeof(line), stdin))
    {

        char first[50];

        if (sscanf(line, "%49s", first) != 1)
            continue;

        if (strcmp(first, "KILL") == 0)
        {
            scanf;
            sscanf(line, "%*s %d %d",
                   &kills[nk].pid,
                   &kills[nk].time);

            kills[nk].done = 0;
            nk++;
        }

        else
        {
            PCB *p = malloc(sizeof(PCB));

            sscanf(line, "%49s %d %d %d %d", p->name, &p->pid, &p->burst, &p->io_start, &p->io_duration);

            p->cpu_done = 0;
            p->io_left = 0;
            p->io_done = 0;
            p->completion = -1;
            p->killed = 0;

            insert(p);
            enqueue(&ready, p);

            total++;
        }
    }

    if (total == 0)
    {
        printf("No processes entered.\n");
        return 0;
    }

    scheduler();
    display();

    return 0;
}
