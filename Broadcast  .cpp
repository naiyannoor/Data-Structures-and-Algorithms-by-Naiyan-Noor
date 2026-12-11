#include <cstdio>

const int MAXN = 10005;
const int MAXM = 60005; // 30,000 undirected edges = 60,000 directed edges

// Static adjacency list (Forward Star)
int head[MAXN];
int to[MAXM];
int nxt[MAXM];
int edge_cnt = 0;

// Graph coloring & BFS queue
int color[MAXN]; // 0: unvisited, 1: FM104.2, 2: FM98.6
int q[MAXN];

void add_edge(int u, int v) {
    to[++edge_cnt] = v;
    nxt[edge_cnt] = head[u];
    head[u] = edge_cnt;
}

bool bfs(int start_node) {
    int front = 0, rear = 0;
    q[rear++] = start_node;
    color[start_node] = 1;

    while (front < rear) {
        int u = q[front++];
        for (int i = head[u]; i != 0; i = nxt[i]) {
            int v = to[i];
            if (color[v] == 0) {
                // Assign the opposite frequency
                color[v] = (color[u] == 1) ? 2 : 1;
                q[rear++] = v;
            } else if (color[v] == color[u]) {
                // Conflict found: adjacent towns have the same band
                return false;
            }
        }
    }
    return true;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    for (int i = 0; i < m; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        add_edge(u, v);
        add_edge(v, u);
    }

    // Check every connected component
    for (int i = 1; i <= n; ++i) {
        if (color[i] == 0) {
            if (!bfs(i)) {
                printf("-1\n");
                return 0;
            }
        }
    }

    printf("1\n");
    return 0;
}
