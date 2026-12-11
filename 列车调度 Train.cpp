#include <cstdio>
#include <cstring>

const int MAXN = 1600005;

int target[MAXN];
int stack_arr[MAXN];
// Each operation takes 5 bytes ("push\n" or "pop\n"), max 2*n operations
char out_buf[MAXN * 10];

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    for (int i = 0; i < n; ++i) {
        scanf("%d", &target[i]);
    }

    int top = 0;       // Current number of compartments in S
    int next_in = 1;   // Next compartment arriving from A
    int buf_pos = 0;   // Current write position in out_buf

    for (int i = 0; i < n; ++i) {
        int needed = target[i];

        while (top == 0 || stack_arr[top - 1] != needed) {
            if (next_in > n || top >= m) {
                printf("No\n");
                return 0;
            }
            stack_arr[top++] = next_in++;
            memcpy(out_buf + buf_pos, "push\n", 5);
            buf_pos += 5;
        }

        --top;
        memcpy(out_buf + buf_pos, "pop\n", 4);
        buf_pos += 4;
    }

    fwrite(out_buf, 1, buf_pos, stdout);
    return 0;
}
