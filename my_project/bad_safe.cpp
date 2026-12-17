#include <cstdio>

int main() {
    char buffer[10];
    snprintf(buffer, 1000, "This is too long");
    return 0;
}