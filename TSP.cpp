
#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;

    int *head = new int[n + 1];
    int *to = new int[m + 1];
    int *nxt = new int[m + 1];
    int *indegree = new int[n + 1]();
    int *dp = new int[n + 1];
    int *q = new int[n + 1];

    for (int i = 1; i <= n; i++) {
        head[i] = -1;
        dp[i] = 1;
    }

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;

        to[i] = v;
        nxt[i] = head[u];
        head[u] = i;

        indegree[v]++;
    }

    int front = 0, rear = 0;

    for (int i = 1; i <= n; i++) {
        if (indegree[i] == 0) {
            q[rear++] = i;
        }
    }

    int ans = 0;

    while (front < rear) {
        int u = q[front++];

        ans = max(ans, dp[u]);

        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];

            dp[v] = max(dp[v], dp[u] + 1);

            indegree[v]--;

            if (indegree[v] == 0) {
                q[rear++] = v;
            }
        }
    }

    cout << ans << '\n';

    delete[] head;
    delete[] to;
    delete[] nxt;
    delete[] indegree;
    delete[] dp;
    delete[] q;

    return 0;
}
