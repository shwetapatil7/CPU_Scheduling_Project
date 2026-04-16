#include "cpu_scheduling.h"

/* Utility */
static Process* find_by_pid(Process plist[], int n, const char *pid) {
    for (int i = 0; i < n; i++)
        if (strcmp(plist[i].pid, pid) == 0)
            return &plist[i];
    return NULL;
}

/* ---------------- FCFS Queue ---------------- */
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

void simulateFCFS(Process plist[], int n) {
    Queue q; q_init(&q);
    int ch; char pid[PIDLEN];

    printf("\n--- FCFS (Queue ADT) ---\n");
    printf("1. Enqueue\n2. Dequeue\n3. Show\n4. Execute (run all)\n5. Exit\n");

    while (1) {
        printf("FCFS> ");
        scanf("%d", &ch);

        if (ch == 1) {
            printf("Enter PID: "); scanf("%s", pid);
            Process *p = find_by_pid(plist, n, pid);
            if (p) q_enqueue(&q, p);
            else printf("Invalid PID.\n");
        }
        else if (ch == 2) q_dequeue(&q);
        else if (ch == 3) q_show(&q);
        else if (ch == 4) {
            printf("Gantt Chart: ");
            while (!q_empty(&q)) {
                Process *p = q_dequeue(&q);
                printf("| %s ", p->pid);
            }
            printf("|\n");
        }
        else if (ch == 5) break;
        else printf("Invalid choice.\n");
    }
}

/* ---------------- Round Robin (Circular Queue) ---------------- */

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
    CircularQueue cq; 
    cq_init(&cq);

    int ch; 
    char pid[PIDLEN];
    int quantum;

    printf("\n--- Round Robin (Circular Queue + Real Execution) ---\n");
    printf("1. Enqueue\n2. Dequeue\n3. Show Queue\n4. Execute Scheduling\n5. Exit\n");

    while (1) {
        printf("RR> ");
        scanf("%d", &ch);

        if (ch == 1) {
            printf("Enter PID: "); scanf("%s", pid);
            Process *p = find_by_pid(plist, n, pid);
            if (p) cq_enqueue(&cq, p);
            else printf("Invalid PID.\n");
        }
        else if (ch == 2) cq_dequeue(&cq);
        else if (ch == 3) cq_show(&cq);

        else if (ch == 4) {
            if (cq_empty(&cq)) {
                printf("Queue empty. Add processes first.\n");
                continue;
            }

            printf("Enter Time Quantum: ");
            scanf("%d", &quantum);

            //Extract queue items into array 
            Process* rrList[MAXP];
            int count = 0;
            int i = cq.front;

            while (1) {
                rrList[count++] = cq.items[i];
                if (i == cq.rear) break;
                i = (i + 1) % MAXP;
            }

            // Copy remaining burst times 
            int remaining[count];
            for (int j = 0; j < count; j++)
                remaining[j] = rrList[j]->burst;

            printf("\n--- REAL ROUND ROBIN EXECUTION ---\n");
            printf("Gantt Chart:\n");

            int time = 0;

            while (1) {
                bool done = true;

                for (int j = 0; j < count; j++) {
                    if (remaining[j] > 0) {
                        done = false;

                        if (remaining[j] > quantum) {
                            printf("| %s (%d -> %d) ", rrList[j]->pid, time, time + quantum);
                            time += quantum;
                            remaining[j] -= quantum;
                        }
                        else {
                            printf("| %s (%d -> %d) ", rrList[j]->pid, time, time + remaining[j]);
                            time += remaining[j];
                            remaining[j] = 0;
                        }
                    }
                }

                if (done) break;
            }

            printf("|\nTotal Time = %d\n", time);
        }

        else if (ch == 5) break;
        else printf("Invalid choice.\n");
    }
}

/* ---------------- SRTF (BST) ---------------- */

static BSTNode* bst_insert(BSTNode *root, Process *p) {
    if (!root) {
        BSTNode *n = malloc(sizeof(BSTNode));
        n->proc = p;
        n->left = n->right = NULL;
        printf("Inserted %s (remaining=%d)\n", p->pid, p->remaining);
        return n;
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

void simulateSRTF(Process plist[], int n) {
    BSTNode *root = NULL;
    int ch;
    char pid[PIDLEN];

    printf("\n--- SRTF (BST ADT) ---\n");
    printf("1. Insert\n2. DeleteMin (execute shortest)\n3. Show Tree\n4. Exit\n");

    while (1) {
        printf("SRTF> ");
        scanf("%d", &ch);

        if (ch == 1) {
            printf("Enter PID: "); scanf("%s", pid);
            Process *p = find_by_pid(plist, n, pid);
            if (p) root = bst_insert(root, p);
            else printf("Invalid PID.\n");
        }

        else if (ch == 2) {
            if (!root) { printf("BST empty.\n"); continue; }
            Process *minP = NULL;
            root = bst_deleteMin(root, &minP);
            printf("Executed %s (remaining=%d)\n", minP->pid, minP->remaining);
            printf("Gantt: | %s |\n", minP->pid);
        }

        else if (ch == 3) {
            if (!root) printf("BST empty.\n");
            else { printf("BST inorder: "); bst_inorder(root); printf("\n"); }
        }

        else if (ch == 4) break;

        else printf("Invalid choice.\n");
    }
}
