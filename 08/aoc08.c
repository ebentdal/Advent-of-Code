#include <stdio.h>
#include <string.h>
#include <math.h>

char seed[256];
long long L;

char find(long long p) {
    while(p >= L) {
        long long q = p - L;
        long long n = (long long)((sqrt(8.0 * q + 1) - 1) / 2) + 1;
        while((n - 1) * n / 2 > q) n--;
        while(n * (n + 1) / 2 <= q) n++;
        long long k = q - (n - 1) * n / 2;
        p = (n - 1) + (n - 1 - k);
    }
    return seed[p];
}

void print_pw(long long start, long long len) {
    for (long long i = 0; i < len; i++) {
        putchar(find(start - 1 + i));
    }
    printf("\n");
}

int main(void) {
    FILE *file = fopen("input.txt", "r");
    if(file == NULL) {
        perror("fopen");
        return 1;
    }

    char line[256];
    long long start = 0, len = 0;

    while(fgets(line, sizeof line, file)) {
        if(sscanf(line, "Seed: %255s", seed) == 1) {
        }
        else if(sscanf(line, "Password start: %lld", &start) == 1) {
        }
        else {
            sscanf(line, "Password length: %lld", &len);
        }
    }

    fclose(file);

    L = strlen(seed);

    print_pw(start, len);

    //part 2
    print_pw(start + 100000000000000LL, len);

    return 0;
}
