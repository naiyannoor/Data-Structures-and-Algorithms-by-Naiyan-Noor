#include <cstdio>

const int MAX_STATES = 40320; // 8! = 40,320 total permutations

struct State {
    int a[8];
};

int fact[8];            // Factorials 0! to 7! for Cantor expansion
int dist[MAX_STATES];   // Minimum steps to reach each state (-1 if unreachable)
State queue[MAX_STATES]; // Fixed-size array queue for BFS

// Precompute factorials for Cantor expansion
void initFactorials() {
    fact[0] = 1;
    for (int i = 1; i < 8; ++i) {
        fact[i] = fact[i - 1] * i;
    }
}

// Convert a permutation of 1..8 into a unique integer in [0, 40319]
int cantorHash(const State& s) {
    int code = 0;
    for (int i = 0; i < 8; ++i) {
        int smaller = 0;
        for (int j = i + 1; j < 8; ++j) {
            if (s.a[j] < s.a[i]) {
                ++smaller;
            }
        }
        code += smaller * fact[7 - i];
    }
    return code;
}

// Inverse of Operation A: Swap top and bottom rows (same as Operation A)
State invOpA(const State& cur) {
    State nxt;
    for (int i = 0; i < 8; ++i) {
        nxt.a[i] = cur.a[7 - i];
    }
    return nxt;
}

// Inverse of Operation B: Cyclic LEFT shift of both rows
State invOpB(const State& cur) {
    State nxt;
    // Top row (left-to-right): shift left
    nxt.a[0] = cur.a[1];
    nxt.a[1] = cur.a[2];
    nxt.a[2] = cur.a[3];
    nxt.a[3] = cur.a[0];
    // Bottom row (stored right-to-left): shift left corresponds to rotating right in array
    nxt.a[4] = cur.a[7];
    nxt.a[5] = cur.a[4];
    nxt.a[6] = cur.a[5];
    nxt.a[7] = cur.a[6];
    return nxt;
}

// Inverse of Operation C: Rotate center 4 elements COUNTER-CLOCKWISE
State invOpC(const State& cur) {
    State nxt = cur;
    nxt.a[1] = cur.a[2];
    nxt.a[2] = cur.a[5];
    nxt.a[5] = cur.a[6];
    nxt.a[6] = cur.a[1];
    return nxt;
}

// Reverse BFS from the solved state "1 2 3 4 5 6 7 8"
void precomputeBFS() {
    for (int i = 0; i < MAX_STATES; ++i) {
        dist[i] = -1;
    }

    State start;
    for (int i = 0; i < 8; ++i) {
        start.a[i] = i + 1;
    }

    int head = 0, tail = 0;
    int startHash = cantorHash(start);
    dist[startHash] = 0;
    queue[tail++] = start;

    while (head < tail) {
        State cur = queue[head++];
        int curDist = dist[cantorHash(cur)];

        State nextStates[3] = { invOpA(cur), invOpB(cur), invOpC(cur) };
        for (int k = 0; k < 3; ++k) {
            int h = cantorHash(nextStates[k]);
            if (dist[h] == -1) {
                dist[h] = curDist + 1;
                queue[tail++] = nextStates[k];
            }
        }
    }
}

int main() {
    initFactorials();
    precomputeBFS();

    int n;
    if (scanf("%d", &n) != 1) return 0;

    while (n--) {
        State query;
        for (int i = 0; i < 8; ++i) {
            scanf("%d", &query.a[i]);
        }
        printf("%d\n", dist[cantorHash(query)]);
    }

    return 0;
}
