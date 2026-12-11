#include <cstdio>
#include <cstring>

// A prime number larger than 2 * 600,000 to minimize hash collisions
const int MAX_M = 1200007;
const int MAX_LEN = 45;

struct HashNode {
    char name[MAX_LEN];
    int count;
};

// Declared globally to avoid stack overflow and stay well within the 256 MB memory limit
HashNode hashTable[MAX_M];

// Polynomial rolling hash function (BKDR Hash)
unsigned int getHash(const char* s) {
    unsigned int hash = 0;
    while (*s) {
        hash = hash * 131 + (*s++);
    }
    return hash % MAX_M;
}

int main() {
    int n;
    // Read the length of the nomination list
    if (scanf("%d", &n) != 1) return 0;

    char current[MAX_LEN];

    for (int i = 0; i < n; ++i) {
        scanf("%s", current);
        unsigned int idx = getHash(current);

        // Resolve hash collisions using Linear Probing
        while (hashTable[idx].count > 0) {
            if (strcmp(hashTable[idx].name, current) == 0) {
                // Increment count when the same nomination is found
                hashTable[idx].count++;

                // Print only on the 2nd appearance (the first time duplication occurs)
                // This preserves the order of first duplication and avoids printing multiple times
                if (hashTable[idx].count == 2) {
                    printf("%s\n", current);
                }
                break;
            }
            idx = (idx + 1) % MAX_M;
        }

        // If the slot is empty, insert the nomination as a first-time entry
        if (hashTable[idx].count == 0) {
            strcpy(hashTable[idx].name, current);
            hashTable[idx].count = 1;
        }
    }

    return 0;
}
