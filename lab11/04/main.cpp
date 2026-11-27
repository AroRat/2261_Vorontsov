#include <iostream>
#include <cstdint>

using namespace std;

int global1[128];
int global2[128];

void printArray(const char* name, int* arr)
{
    uintptr_t first = reinterpret_cast<uintptr_t>(&arr[0]);
    uintptr_t last = reinterpret_cast<uintptr_t>(&arr[127]);

    cout << name << endl;
    cout << "  First element: " << static_cast<void*>(&arr[0]) << endl;
    cout << "  Last element: " << static_cast<void*>(&arr[127]) << endl;
    cout << "  Distance: " << last - first << " b" << endl;
    cout << endl;
}

void printPair(const char* name, int* arr1, int* arr2)
{
    uintptr_t addr1 = reinterpret_cast<uintptr_t>(&arr1[0]);
    uintptr_t addr2 = reinterpret_cast<uintptr_t>(&arr2[0]);

    cout << name << endl;
    cout << "  Distance between massive's frist elements: " << (addr1 > addr2 ? addr1 - addr2 : addr2 - addr1) << " b" << endl;
    cout << endl;
}

int main()
{
    static int static1[128];
    static int static2[128];

    int stack1[128];
    int stack2[128];

    int* heap1 = new int[128];
    int* heap2 = new int[128];

    cout << "=== Global arrays ===" << endl;
    printArray("global1", global1);
    printArray("global2", global2);
    printPair("Global pair", global1, global2);

    cout << "=== Static arrays ===" << endl;
    printArray("static1", static1);
    printArray("static2", static2);
    printPair("Static pair", static1, static2);

    cout << "=== Stack arrays ===" << endl;
    printArray("stack1", stack1);
    printArray("stack2", stack2);
    printPair("Stack pair", stack1, stack2);

    cout << "=== Heap arrays ===" << endl;
    printArray("heap1", heap1);
    printArray("heap2", heap2);
    printPair("Heap pair", heap1, heap2);

    delete[] heap1;
    delete[] heap2;
}