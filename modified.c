#include "cpu_scheduling.h"

/* ============================================================
                        UTILITY
   ============================================================ */

/* Find process by PID */
static Process* find_by_pid(Process plist[], int n, const char *pid) {
    for (int i = 0; i < n; i++)
        if (strcmp(plist[i].pid, pid) == 0)
            return &plist[i];
    return NULL;
}

/* Create NEW process dynamically (increments local n) */
static Process* create_new_process(Process plist[], int *n, const char *pid) {
    if (*n >= MAXP) {
        printf("Maximum number of processes reached.\n");
        return NULL;
    }

    printf("Enter Arrival and Burst for %s: ", pid);
    if (scanf("%d %d", &plist[*n].arrival, &plist[*n].burst) != 2) {
        printf("Invalid input.\n");
        return NULL;
    }

    strncpy(plist[*n].pid, pid, PIDLEN-1);
    plist[*n].pid[PIDLEN-1] = '\0';
    plist[*n].remaining = plist[*n].burst;

    (*n)++;
    return &plist[*n - 1];
}


#define MAX_GANTT_EVENTS 1000

static void gantt_init(char gantt[][PIDLEN], int *gcount) {
    *gcount = 0;
}

static void gantt_add(char gantt[][PIDLEN], int *gcount, const char *pid) {
    if (*gcount >= MAX_GANTT_EVENTS) return;
    strncpy(gantt[*gcount], pid, PIDLEN-1);
    gantt[*gcount][PIDLEN-1] = '\0';
    (*gcount)++;
}

static void gantt_print(char gantt[][PIDLEN], int gcount) {
    if (gcount == 0) {
        printf("Gantt Chart: (empty)\n");
        return;
    }
    printf("Gantt Chart: ");
    for (int i = 0; i < gcount; ++i) {
        printf("| %s ", gantt[i]);
    }
    printf("|\n");
}


                        // FCFS QUEUE
 

static void q_init(Queue *q) { q->front = q->rear = -1; }
static bool q_empty(Queue *q) { return q->front == -1; }
static bool q_full(Queue *q) { return q->rear == MAXP - 1; }

static void q_enqueue(Queue *q, Process *p) {
    if (q_full(q)) { printf("Queue full.\n"); return; }
    if (q_empty(q)) q->front = 0;
    q->items[++q->rear] = p;
    printf("Enqueued: %s\n", p->pid);
}

static Process* q_dequeue(Queue *q) {
    if (q_empty(q)) { printf("Queue empty.\n"); return NULL; }
    Process *p = q->items[q->front];
    if (q->front == q->rear) q->front = q->rear = -1;
    else q->front++;
    printf("Dequeued: %s\n", p->pid);
    return p;
}

static void q_show(Queue *q) {
    if (q_empty(q)) { printf("Queue empty.\n"); return; }
    printf("Queue: [ ");
    for (int i = q->front; i <= q->rear; i++)
        printf("%s ", q->items[i]->pid);
    printf("]\n");
}


                    // FCFS EXECUTION (interactive + GANTT)
 

void simulateFCFS(Process plist[], int n) {
    Queue q; q_init(&q);
    int ch;
    char pid[PIDLEN];

    /* Gantt storage */
    char gantt[MAX_GANTT_EVENTS][PIDLEN];
    int gcount = 0;
    gantt_init(gantt, &gcount);

    printf("\n--- FCFS (Interactive) ---\n");
    printf("1. Enqueue\n2. Dequeue\n3. Show\n4. Execute (interactive)\n5. Show Gantt\n6. Exit\n");

    while (1) {
        printf("FCFS> ");
        if (scanf("%d", &ch) != 1) { while(getchar()!='\n'); continue; }

        if (ch == 1) { /* ENQUEUE */
            printf("Enter PID: ");
            scanf("%s", pid);

            Process *p = find_by_pid(plist, n, pid);
            if (!p) p = create_new_process(plist, &n, pid);

            if (p && p->remaining > 0)
                q_enqueue(&q, p);
            else
                printf("Invalid or finished process.\n");
        }

        else if (ch == 2) { /* DEQUEUE */
            q_dequeue(&q);
        }

        else if (ch == 3) { /* SHOW QUEUE */
            q_show(&q);
        }

        else if (ch == 4) { /* EXEC INTERACTIVE */
            printf("\n--- FCFS EXECUTION ---\n");
            printf("1. Run next\n2. Add PID\n3. Show Queue\n4. Stop\n");

            int ex;
            while (1) {
                printf("FCFS-Exec> ");
                if (scanf("%d", &ex) != 1) { while(getchar()!='\n'); continue; }

                if (ex == 1) { /* RUN NEXT */
                    if (q_empty(&q)) {
                        printf("Queue empty.\n");
                        continue;
                    }

                    Process *p = q_dequeue(&q);
                    if (!p) continue;

                    printf("Running %s fully (%d units)\n", p->pid, p->remaining);

                    /* Record in Gantt */
                    gantt_add(gantt, &gcount, p->pid);

                    p->remaining = 0;
                }

                else if (ex == 2) { /* ADD PID DURING EXEC */
                    printf("Enter PID: ");
                    scanf("%s", pid);

                    Process *p = find_by_pid(plist, n, pid);
                    if (!p) p = create_new_process(plist, &n, pid);

                    if (p && p->remaining > 0)
                        q_enqueue(&q, p);
                    else
                        printf("Invalid or finished.\n");
                }

                else if (ex == 3) q_show(&q);

                else if (ex == 4) {
                    printf("Stopping FCFS execution.\n");
                    break;
                }

                else printf("Invalid.\n");
            }
        }

        else if (ch == 5) { /* Show Gantt */ 
            gantt_print(gantt, gcount);
        }

        else if (ch == 6) break;

        else printf("Invalid choice.\n");
    }
}

 
                        // ROUND ROBIN
   
static void cq_init(CircularQueue *cq) { cq->front = cq->rear = -1; }
static bool cq_empty(CircularQueue *cq) { return cq->front == -1; }
static bool cq_full(CircularQueue *cq) { return ((cq->rear + 1) % MAXP) == cq->front; }

static void cq_enqueue(CircularQueue *cq, Process *p) {
    if (cq_full(cq)) { printf("Circular queue full.\n"); return; }
    if (cq_empty(cq)) cq->front = 0;
    cq->rear = (cq->rear + 1) % MAXP;
    cq->items[cq->rear] = p;
    printf("Enqueued: %s\n", p->pid);
}

static Process* cq_dequeue(CircularQueue *cq) {
    if (cq_empty(cq)) { printf("Circular queue empty.\n"); return NULL; }
    Process *p = cq->items[cq->front];
    if (cq->front == cq->rear) cq->front = cq->rear = -1;
    else cq->front = (cq->front + 1) % MAXP;
    printf("Dequeued: %s\n", p->pid);
    return p;
}

static void cq_show(CircularQueue *cq) {
    if (cq_empty(cq)) { printf("Circular queue empty.\n"); return; }
    printf("Circular Queue: [ ");
    int i = cq->front;
    while (1) {
        printf("%s ", cq->items[i]->pid);
        if (i == cq->rear) break;
        i = (i + 1) % MAXP;
    }
    printf("]\n");
}



void simulateRR(Process plist[], int n) {
    CircularQueue cq; cq_init(&cq);

    int ch, quantum;
    char pid[PIDLEN];

    /* Gantt storage */
    char gantt[MAX_GANTT_EVENTS][PIDLEN];
    int gcount = 0;
    gantt_init(gantt, &gcount);

    printf("\n--- ROUND ROBIN (Interactive) ---\n");
    printf("1. Enqueue\n2. Dequeue\n3. Show\n4. Execute (interactive)\n5. Show Gantt\n6. Exit\n");

    while (1) {
        printf("RR> ");
        if (scanf("%d", &ch) != 1) { while(getchar()!='\n'); continue; }

        if (ch == 1) { /* ENQUEUE */
            printf("Enter PID: ");
            scanf("%s", pid);

            Process *p = find_by_pid(plist, n, pid);
            if (!p) p = create_new_process(plist, &n, pid);

            if (p && p->remaining > 0)
                cq_enqueue(&cq, p);
            else
                printf("Invalid or finished.\n");
        }

        else if (ch == 2) cq_dequeue(&cq);

        else if (ch == 3) cq_show(&cq);

        else if (ch == 4) { /* EXECUTION */
            if (cq_empty(&cq)) { printf("Queue empty.\n"); continue; }

            printf("Enter Quantum: ");
            if (scanf("%d", &quantum) != 1) { while(getchar()!='\n'); continue; }
            if (quantum <= 0) { printf("Quantum must be positive.\n"); continue; }

            int time = 0;
            printf("\n--- RR EXECUTION ---\n");
            printf("1. Run next quantum\n2. Add PID\n3. Show queue\n4. Stop\n");

            int ex;
            while (1) {
                printf("RR-Exec> ");
                if (scanf("%d", &ex) != 1) { while(getchar()!='\n'); continue; }

                if (ex == 1) {
                    if (cq_empty(&cq)) { printf("Queue empty.\n"); continue; }

                    Process *p = cq_dequeue(&cq);
                    if (!p) continue;

                    if (p->remaining > quantum) {
                        printf("Running %s for %d (%d->%d)\n", p->pid, quantum, time, time + quantum);

                        /* record slice */
                        gantt_add(gantt, &gcount, p->pid);

                        p->remaining -= quantum;
                        time += quantum;

                        cq_enqueue(&cq, p);
                    } else {
                        printf("Running %s for %d (%d->%d) [FINISHED]\n", p->pid, p->remaining, time, time + p->remaining);

                        /* record final slice */
                        gantt_add(gantt, &gcount, p->pid);

                        time += p->remaining;
                        p->remaining = 0;
                        /* do not re-enqueue */
                    }
                }

                else if (ex == 2) {
                    printf("Enter PID: ");
                    scanf("%s", pid);

                    Process *p = find_by_pid(plist, n, pid);
                    if (!p) p = create_new_process(plist, &n, pid);

                    if (p && p->remaining > 0)
                        cq_enqueue(&cq, p);
                }

                else if (ex == 3) cq_show(&cq);

                else if (ex == 4) {
                    printf("Stopping RR execution.\n");
                    break;
                }

                else printf("Invalid.\n");
            }
        }

        else if (ch == 5) {
            gantt_print(gantt, gcount);
        }

        else if (ch == 6) break;

        else printf("Invalid.\n");
    }
}

/* ============================================================
                            SRTF
   ============================================================ */

static BSTNode* bst_insert(BSTNode *root, Process *p) {
    if (!root) {
        BSTNode *node = malloc(sizeof(BSTNode));
        node->proc = p;
        node->left = node->right = NULL;
        printf("Inserted %s (%d)\n", p->pid, p->remaining);
        return node;
    }

    if (p->remaining < root->proc->remaining)
        root->left = bst_insert(root->left, p);
    else
        root->right = bst_insert(root->right, p);

    return root;
}

static BSTNode* bst_deleteMin(BSTNode *root, Process **minProc) {
    if (!root) return NULL;

    if (!root->left) {
        *minProc = root->proc;
        BSTNode *r = root->right;
        free(root);
        return r;
    }

    root->left = bst_deleteMin(root->left, minProc);
    return root;
}

static void bst_inorder(BSTNode *root) {
    if (!root) return;
    bst_inorder(root->left);
    printf("%s(%d) ", root->proc->pid, root->proc->remaining);
    bst_inorder(root->right);
}


                    // SRTF EXECUTION (interactive + GANTT)


void simulateSRTF(Process plist[], int n) {
    BSTNode *root = NULL;
    int ch;
    char pid[PIDLEN];

    /* Gantt storage */
    char gantt[MAX_GANTT_EVENTS][PIDLEN];
    int gcount = 0;
    gantt_init(gantt, &gcount);

    printf("\n--- SRTF (Interactive) ---\n");
    printf("1. Insert PID\n2. Execute Shortest\n3. Show Tree\n4. Show Gantt\n5. Exit\n");

    while (1) {
        printf("SRTF> ");
        if (scanf("%d", &ch) != 1) { while(getchar()!='\n'); continue; }

        if (ch == 1) { /* INSERT */
            printf("Enter PID: ");
            scanf("%s", pid);

            Process *p = find_by_pid(plist, n, pid);
            if (!p) p = create_new_process(plist, &n, pid);

            if (p && p->remaining > 0)
                root = bst_insert(root, p);
            else
                printf("Invalid or finished.\n");
        }

        else if (ch == 2) { /* EXECUTE SHORTEST */
            if (!root) { printf("Tree empty.\n"); continue; }

            Process *minP = NULL;
            root = bst_deleteMin(root, &minP);

            if (minP) {
                printf("Executing %s (%d units) ... finished\n", minP->pid, minP->remaining);

                /* record */
                gantt_add(gantt, &gcount, minP->pid);

                minP->remaining = 0;
            }
        }

        else if (ch == 3) { /* SHOW TREE */
            if (!root) printf("Tree empty.\n");
            else {
                printf("Tree: ");
                bst_inorder(root);
                printf("\n");
            }
        }

        else if (ch == 4) {
            gantt_print(gantt, gcount);
        }

        else if (ch == 5) break;

        else printf("Invalid.\n");
    }
}
