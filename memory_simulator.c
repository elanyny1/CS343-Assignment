#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MEMORY_PAGES 100
#define PAGE_SIZE 160
#define START_ADDRESS 2000

typedef struct {
    int processId;
    int startAddress;
    int sizeMB;
    int unusedMB;
} Process;

int memory[MEMORY_PAGES];

int userMemoryAllocation(Process processes[]) {
    int currentPage = 0;
    int currentAddress = START_ADDRESS;
    int processId = 1;
    int count = 0;

    while (currentPage < MEMORY_PAGES) {
        int randomNum = rand() % 30 + 1;
        int processSize = randomNum * 80;

        int pagesNeeded = processSize / PAGE_SIZE;
        if (processSize % PAGE_SIZE != 0) {
            pagesNeeded++;
        }

        if (currentPage + pagesNeeded > MEMORY_PAGES) {
            break;
        }

        int totalAllocated = pagesNeeded * PAGE_SIZE;
        int unusedSpace = totalAllocated - processSize;

        for (int i = currentPage; i < currentPage + pagesNeeded; i++) {
            memory[i] = processId;
        }

        processes[count].processId = processId;
        processes[count].startAddress = currentAddress;
        processes[count].sizeMB = processSize;
        processes[count].unusedMB = unusedSpace;

        currentPage += pagesNeeded;
        currentAddress += totalAllocated;
        processId++;
        count++;
    }

    return count;
}

void printMemory() {
    int i;

    printf("\nMemory Array:\n");
    for (i = 0; i < MEMORY_PAGES; i++) {
        printf("%d ", memory[i]);
    }
    printf("\n");
}

void printReport(Process processes[], int count) {
    int i;

    printf("\nSummary Report\n");
    printf("Process Id\tStarting Memory Address\tSize of Process MB\tUnused Space MB\n");

    for (i = 0; i < count; i++) {
        printf("%d\t\t%d\t\t\t%d\t\t\t%d\n",
               processes[i].processId,
               processes[i].startAddress,
               processes[i].sizeMB,
               processes[i].unusedMB);
    }
}

int main() {
    Process processes[MEMORY_PAGES];
    int totalProcesses;

    srand(time(NULL));

    for (int i = 0; i < MEMORY_PAGES; i++) {
        memory[i] = 0;
    }

    totalProcesses = userMemoryAllocation(processes);

    printMemory();
    printReport(processes, totalProcesses);

    return 0;
}
