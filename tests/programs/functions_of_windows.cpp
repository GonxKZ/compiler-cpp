// A program can call Windows without anything in between.
//
// rows: N1-16
// output:
//   1
//   7
//   1234
//   0
//   1

extern "C" int printf(const char*, ...);

extern "C" {
unsigned long GetCurrentProcessId();
unsigned long GetLastError();
void SetLastError(unsigned long code);
int lstrlenA(const char* text);
void* GetProcessHeap();
void* HeapAlloc(void* heap, unsigned long flags, unsigned long long size);
int HeapFree(void* heap, unsigned long flags, void* memory);
}

int main() {
    printf("%d\n", GetCurrentProcessId() != 0);
    printf("%d\n", lstrlenA("windows"));
    SetLastError(1234);
    printf("%lu\n", GetLastError());

    void* heap = GetProcessHeap();
    int* number = static_cast<int*>(HeapAlloc(heap, 8, sizeof(int)));
    printf("%d\n", *number);
    printf("%d\n", HeapFree(heap, 0, number) != 0);
    return 0;
}
