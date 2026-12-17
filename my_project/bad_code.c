#include <string.h>
#include <stdio.h>

int main() {
    char buffer[10];
    // Тут опасная функция
    strcpy(buffer, "This is too long");
    return 0;
}