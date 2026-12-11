
#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;

    int *st = new int[n + 1];
    char *ops = new char[2 * n + 1];

    int top = 0;
    int next = 1;
    int count = 0;
    bool possible = true;

    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;

        while (next <= x) {
            if (top >= m) {
                possible = false;
                break;
            }

            st[top++] = next++;
            ops[count++] = 'P';
        }

        if (!possible)
            break;

        if (top == 0 || st[top - 1] != x) {
            possible = false;
            break;
        }

        top--;
        ops[count++] = 'O';
    }

    if (!possible) {
        cout << "no\n";
    } else {
        for (int i = 0; i < count; i++) {
            if (ops[i] == 'P')
                cout << "push\n";
            else
                cout << "pop\n";
        }
    }

    delete[] st;
    delete[] ops;

    return 0;
}
