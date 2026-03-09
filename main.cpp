#include <iostream>
#include <random>

using namespace std;

struct ProcessRecord {
    int pid;
    long long startAddress;
    int processSizeMB;
    int unusedMB;
};

static int ceilDiv(int a, int b) {
    return (a + b - 1) / b;
}

int main() {
    const int totalPages = 100;
    const int pageSizeMB = 160;
    const long long startBaseAddress = 2000;

    int memory[totalPages];
    int i = 0;
    for (; i < totalPages; i++) memory[i] = 0;

    ProcessRecord records[totalPages];
    int recordCount = 0;

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(1, 30); // inclusive 1..30

    int usedPages = 0;
    int pid = 1;
    long long currentAddress = startBaseAddress;

    while (usedPages < totalPages) {
        int r = dist(gen);
        int processSizeMB = r * 80;

        int pagesNeeded = ceilDiv(processSizeMB, pageSizeMB);
        int remaining = totalPages - usedPages;

        if (pagesNeeded > remaining) {
            continue;
        }

        for (int i = usedPages; i < usedPages + pagesNeeded; i++) {
            memory[i] = pid;
        }

        int allocatedMB = pagesNeeded * pageSizeMB;
        int unusedMB = allocatedMB - processSizeMB;

        records[recordCount].pid = pid;
        records[recordCount].startAddress = currentAddress;
        records[recordCount].processSizeMB = processSizeMB;
        records[recordCount].unusedMB = unusedMB;
        recordCount++;

        currentAddress += allocatedMB;
        usedPages += pagesNeeded;
        pid++;
    }

    cout << "ProcessId\tStartingMemoryAddress\tProcessSizeMB\tUnusedMB\n";
    i = 0;
    for (; i < recordCount; i++) {
        cout << records[i].pid << "\t\t" << records[i].startAddress << "\t\t\t"
             << records[i].processSizeMB << "\t\t" << records[i].unusedMB << "\n";
    }

    cout << "\nPIDs:\n";
    i = 0;
    for (; i < totalPages; i++) {
        cout << i << ":" << memory[i] << ", "; //Page#:PID
    }
    cout << "\n";


    return 0;
}
