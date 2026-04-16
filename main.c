#include "cpu_scheduling.h"

int main() {
    Process plist[MAXP];
    int n;

    printf("Enter number of processes (max %d): ", MAXP);
    scanf("%d", &n);
    for (int i = 0; i < n; ++i) {
        printf("Enter PID Arrival Burst for P%d: ", i + 1);
        scanf("%s %d %d", plist[i].pid, &plist[i].arrival, &plist[i].burst);
        plist[i].remaining = plist[i].burst;
    }

    int ch;
    while (1) {
        for (int i = 0; i < n; ++i) plist[i].remaining = plist[i].burst;

        printf("\n=== MAIN MENU ===\n");
        printf("1. FCFS (Queue)\n");
        printf("2. Round Robin (Circular Queue)\n");
        printf("3. SRTF (BST)\n");
        printf("4. Exit\n");
        printf("Choose: ");
        scanf("%d", &ch);

        if (ch == 1) simulateFCFS(plist, n);
        else if (ch == 2) simulateRR(plist, n);
        else if (ch == 3) simulateSRTF(plist, n);
        else if (ch == 4) { printf("Exiting.\n"); break; }
        else printf("Invalid choice.\n");
    }

    return 0;
}
//  gcc main.c cpu_scheduling.c -o scheduler
// .\scheduler.exe
