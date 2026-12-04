#include <stdio.h>

#define MAX_FRAMES 10
#define MAX_REF 100

int find_page(int frames[], int count, int page) {
    for (int i = 0; i < count; i++) {
        if (frames[i] == page)
            return i;
    }
    return -1;
}

void print_frames(int frames[], int count) {
    for (int i = 0; i < count; i++) {
        if (frames[i] == -1)
            printf("- ");
        else
            printf("%d ", frames[i]);
    }
}

void run_fifo(int pages[], int n, int frameCount,
              int *hits, int *faults) {
    int frames[MAX_FRAMES];
    int next = 0;

    *hits = 0;
    *faults = 0;

    for (int i = 0; i < frameCount; i++)
        frames[i] = -1;

    printf("\n--- FIFO Page Replacement ---\n");
    printf("Page\tFrames\t\tStatus\n");

    for (int i = 0; i < n; i++) {
        int pos = find_page(frames, frameCount, pages[i]);

        if (pos != -1) {
            (*hits)++;
            printf("%d\t", pages[i]);
            print_frames(frames, frameCount);
            printf("\tHIT\n");
        } else {
            frames[next] = pages[i];
            next = (next + 1) % frameCount;
            (*faults)++;

            printf("%d\t", pages[i]);
            print_frames(frames, frameCount);
            printf("\tFAULT\n");
        }
    }
}

void run_lru(int pages[], int n, int frameCount,
             int *hits, int *faults) {
    int frames[MAX_FRAMES];
    int lastUsed[MAX_FRAMES];

    *hits = 0;
    *faults = 0;

    for (int i = 0; i < frameCount; i++) {
        frames[i] = -1;
        lastUsed[i] = -1;
    }

    printf("\n--- LRU Page Replacement ---\n");
    printf("Page\tFrames\t\tStatus\n");

    for (int i = 0; i < n; i++) {
        int pos = find_page(frames, frameCount, pages[i]);

        if (pos != -1) {
            (*hits)++;
            lastUsed[pos] = i;

            printf("%d\t", pages[i]);
            print_frames(frames, frameCount);
            printf("\tHIT\n");
        } else {
            int victim = -1;

            for (int j = 0; j < frameCount; j++) {
                if (frames[j] == -1) {
                    victim = j;
                    break;
                }
            }

            if (victim == -1) {
                victim = 0;
                for (int j = 1; j < frameCount; j++) {
                    if (lastUsed[j] < lastUsed[victim])
                        victim = j;
                }
            }

            frames[victim] = pages[i];
            lastUsed[victim] = i;
            (*faults)++;

            printf("%d\t", pages[i]);
            print_frames(frames, frameCount);
            printf("\tFAULT\n");
        }
    }
}

int main(void) {
    int pages[MAX_REF];
    int n, frameCount;
    int fifoHits, fifoFaults, lruHits, lruFaults;

    printf("PageSim: FIFO and LRU Comparison\n");
    printf("Enter number of page references (1-%d): ", MAX_REF);

    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_REF) {
        printf("Invalid number of references.\n");
        return 1;
    }

    printf("Enter the page reference string: ");
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &pages[i]) != 1) {
            printf("Invalid page reference.\n");
            return 1;
        }
    }

    printf("Enter number of frames (1-%d): ", MAX_FRAMES);
    if (scanf("%d", &frameCount) != 1 ||
        frameCount < 1 || frameCount > MAX_FRAMES) {
        printf("Invalid number of frames.\n");
        return 1;
    }

    run_fifo(pages, n, frameCount, &fifoHits, &fifoFaults);
    run_lru(pages, n, frameCount, &lruHits, &lruFaults);

    printf("\n--- Final Comparison ---\n");
    printf("Algorithm\tHits\tPage Faults\n");
    printf("FIFO\t\t%d\t%d\n", fifoHits, fifoFaults);
    printf("LRU\t\t%d\t%d\n", lruHits, lruFaults);

    if (fifoFaults < lruFaults)
        printf("FIFO had fewer page faults for this input.\n");
    else if (lruFaults < fifoFaults)
        printf("LRU had fewer page faults for this input.\n");
    else
        printf("Both algorithms had the same number of page faults.\n");

    return 0;
}
