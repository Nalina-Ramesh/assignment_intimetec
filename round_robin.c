#include <stdio.h>
#include <string.h>
#include <stdlib.h>
int completed = 0;
int count = 0;
int time_quanta;
int total_time = 0;
float avg_wt;
float avg_tat;
struct process
{
    int pid;
    int at;
    int bt;
    int wt;
    int ct;
    int tat;
    int remt;
    struct process *next;
    struct process *prev;
};

struct process *head = NULL;

void insert(int pid, int at, int bt)
{
    struct process *new = malloc(sizeof(struct process));
    if (new == NULL)
    {
        printf("no memory\n");
        return;
    }
    new->pid = pid;
    new->at = at;
    new->bt = bt;
    new->wt = 0;
    new->ct = 0;
    new->tat = 0;
    new->remt = bt;
    new->next = new;

    new->prev = new;
    count++;
    if (head == NULL)
    {
        head = new;
        printf("process added successfully\n");
        return;
    }
    struct process *last = head->prev;
    last->next = new;
    new->prev = last;
    new->next = head;
    head->prev = new;
    printf("process added successfully\n");
}

void complete_process()
{
    struct process *cur = head;
    struct process *prev_nd = head->prev;
    while (head != NULL && completed != count)
    {
        if (cur->remt > time_quanta)
        {
            total_time += time_quanta;
            cur->remt -= time_quanta;
            prev_nd = cur;
            cur = cur->next;
        }
        else
        {
            total_time += cur->remt;
            cur->remt = 0;
            printf("process %d complete\n", cur->pid);
            calculate(cur);
            struct process *temp = cur;

            if (cur->next == cur)
            {
                head = NULL;
                cur = NULL;
            }
            else
            {
                prev_nd->next = cur->next;
                cur->next->prev = prev_nd;
                if (cur == head)
                    head = cur->next;
                cur = cur->next;
            }
            free(temp);
            completed++;
        }
    }

    printf("All processes completed\n");
}

void calculate(struct process *cur)
{
    cur->ct = total_time;
    cur->tat = cur->ct - cur->at;
    cur->wt = cur->tat - cur->bt;
    avg_wt += cur->wt;
    avg_tat += cur->tat;
    printf("PID: %d\n", cur->pid);
    printf("Arrival Time: %d\n", cur->at);
    printf("Burst Time: %d\n", cur->bt);
    printf("Completion Time: %d\n", cur->ct);
    printf("Turnaround Time: %d\n", cur->tat);
    printf("Waiting Time: %d\n\n", cur->wt);
}

int main()
{
    char cmd[100];
    int at, bt, pid;
    printf("enter the round robin process time quanta:");
    scanf("%d", &time_quanta);
    while (scanf("%s", cmd) == 1)
    {
        if (strcmp(cmd, "INSERT") == 0)
        {
            scanf("%d %d %d", &pid, &at, &bt);
            insert(pid, at, bt);
        }
        else if (strcmp(cmd, "COMPUTE") == 0)
        {
            complete_process();
            printf("avg_waiting time =%.2f\n", (avg_wt / count));
            printf("avg turnaround time=%.2f\n", (avg_tat / count));
        }
        else
        {
            break;
        }
    }
}
