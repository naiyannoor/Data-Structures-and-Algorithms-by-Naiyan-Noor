#include <cstdio>

const int MAXN = 1000005;
const int MAXM = 1000005;

// Static adjacency list (Forward Star) to replace std::vector
int head[MAXN];
int to[MAXM];
int nxt[MAXM];
int edge_cnt = 0;

int in_deg[MAXN];
int dp[MAXN]; // dp[i] = max villages visited ending at village i
int q[MAXN];  // Manual queue to replace std::queue

inline void add_edge(int u, int v) {
    to[++edge_cnt] = v;
    nxt[edge_cnt] = head[u];
    head[u] = edge_cnt;
    in_deg[v]++;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        add_edge(u, v);
    }

    int front = 0, rear = 0;
    int max_villages = 1; // At least 1 village can always be visited

    // Initialize DP values and push all zero in-degree vertices into the queue
    for (int i = 1; i <= n; i++) {
        dp[i] = 1;
        if (in_deg[i] == 0) {
            q[rear++] = i;
        }
    }

    // Kahn's Topological Sort + Longest Path DP
    while (front < rear) {
        int u = q[front++];

        if (dp[u] > max_villages) {
            max_villages = dp[u];
        }

        for (int e = head[u]; e != 0; e = nxt[e]) {
            int v = to[e];

            // Relax the longest path ending at v
            if (dp[u] + 1 > dp[v]) {
                dp[v] = dp[u] + 1;
            }

            in_deg[v]--;
            if (in_deg[v] == 0) {
                q[rear++] = v;
            }
        }
    }

    printf("%d\n", max_villages);

    return 0;
}
