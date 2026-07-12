#include <iostream>
#include <vector>
using namespace std;

struct Block {
    int start;
    int size;
    bool free;
    int pid;
};

vector<Block> memory;
int totalSize = 1000;
int algo;

void initMemory() {
    Block b;
    b.start = 0;
    b.size = totalSize;
    b.free = true;
    b.pid = -1;
    memory.push_back(b);
}

int findBlock(int size) {
    int chosen = -1;
    for (int i = 0; i < memory.size(); i++) {
        if (memory[i].free && memory[i].size >= size) {
            if (algo == 1) {
                chosen = i;
                break;
            } else if (algo == 2) {
                if (chosen == -1 || memory[i].size < memory[chosen].size)
                    chosen = i;
            } else {
                if (chosen == -1 || memory[i].size > memory[chosen].size)
                    chosen = i;
            }
        }
    }
    return chosen;
}

void allocate(int pid, int size) {
    int i = findBlock(size);
    if (i == -1) {
        cout << "Cannot allocate " << size << " bytes to process " << pid << " (no suitable block)" << endl;
        return;
    }
    int startAddr = memory[i].start;
    if (memory[i].size > size) {
        Block newBlock;
        newBlock.start = memory[i].start + size;
        newBlock.size = memory[i].size - size;
        newBlock.free = true;
        newBlock.pid = -1;
        memory[i].size = size;
        memory[i].free = false;
        memory[i].pid = pid;
        memory.insert(memory.begin() + i + 1, newBlock);
    } else {
        memory[i].free = false;
        memory[i].pid = pid;
    }
    cout << "Allocated " << size << " bytes to process " << pid << " at address " << startAddr << endl;
}

void deallocate(int pid) {
    for (int i = 0; i < memory.size(); i++) {
        if (!memory[i].free && memory[i].pid == pid) {
            memory[i].free = true;
            memory[i].pid = -1;
        }
    }
    for (int i = 0; i < memory.size() - 1; i++) {
        if (memory[i].free && memory[i + 1].free) {
            memory[i].size = memory[i].size + memory[i + 1].size;
            memory.erase(memory.begin() + i + 1);
            i--;
        }
    }
    cout << "Freed memory of process " << pid << endl;
}

void printMemory() {
    cout << "\nMemory state:" << endl;
    for (int i = 0; i < memory.size(); i++) {
        cout << "Address " << memory[i].start
             << " - " << (memory[i].start + memory[i].size - 1)
             << "   Size: " << memory[i].size << "   ";
        if (memory[i].free) cout << "FREE";
        else cout << "Process " << memory[i].pid;
        cout << endl;
    }
    int totalFree = 0;
    int largest = 0;
    for (int i = 0; i < memory.size(); i++) {
        if (memory[i].free) {
            totalFree = totalFree + memory[i].size;
            if (memory[i].size > largest) largest = memory[i].size;
        }
    }
    cout << "Total free: " << totalFree << " bytes,  Largest free block: " << largest << " bytes" << endl;
    cout << "External fragmentation: " << (totalFree - largest) << " bytes\n" << endl;
}

int main() {
    initMemory();
    cout << "Choose algorithm: 1 = First Fit, 2 = Best Fit, 3 = Worst Fit: ";
    cin >> algo;

    int choice;
    while (true) {
        cout << "1.Allocate  2.Free  3.Show memory  4.Exit : ";
        cin >> choice;
        if (choice == 1) {
            int pid, size;
            cout << "Enter process id and size: ";
            cin >> pid >> size;
            allocate(pid, size);
        } else if (choice == 2) {
            int pid;
            cout << "Enter process id to free: ";
            cin >> pid;
            deallocate(pid);
        } else if (choice == 3) {
            printMemory();
        } else {
            break;
        }
    }
    return 0;
}



/*
1
1
1 200
1
2 300
1
3 100
3
2
2
3
1
4 250
3
4
*/