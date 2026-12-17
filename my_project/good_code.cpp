#include <cstring>
#include <cstdio>

int main() {
    char buffer[10];
    snprintf(buffer, sizeof(buffer), "This is safe");
    fgets(buffer, sizeof(buffer), stdin);
    return 0;
}