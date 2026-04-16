#ifndef CPU_SCHEDULING_H
#define CPU_SCHEDULING_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAXP 10
#define PIDLEN 16

typedef struct {
    char pid[PIDLEN];
    int arrival;
    int burst;
    int remaining;
} Process;

/* Queue for FCFS */
typedef struct {
    Process* items[MAXP];
    int front, rear;
} Queue;

/* Circular Queue for Round Robin */
typedef struct {
    Process* items[MAXP];
    int front, rear;
} CircularQueue;

/* BST node for SRTF */
typedef struct BSTNode {
    Process* proc;
    struct BSTNode *left, *right;
} BSTNode;

/* Simulation functions */
void simulateFCFS(Process plist[], int n);
void simulateRR(Process plist[], int n);
void simulateSRTF(Process plist[], int n);

#endif
