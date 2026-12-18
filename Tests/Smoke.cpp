#include <windows.h>
#include <cstdio>
int main() { std::printf("Skyfront Win64 %zu\n", sizeof(void*)*8); return sizeof(void*)==8 ? 0 : 1; }
