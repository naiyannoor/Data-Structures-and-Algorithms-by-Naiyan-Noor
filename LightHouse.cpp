
#include <iostream>
using namespace std;

struct Point {
    long long x, y;
};

Point p[1000005];
Point temp[1000005];

long long a[1000005];
long long b[1000005];

int n;

// Sort points according to X coordinate
void sortPoints(int l, int r) {
    if (l >= r) return;

    int mid = (l + r) / 2;

    sortPoints(l, mid);
    sortPoints(mid + 1, r);

    int i = l;
    int j = mid + 1;
    int k = l;

    while (i <= mid && j <= r) {
        if (p[i].x < p[j].x) {
            temp[k++] = p[i++];
        } else {
            temp[k++] = p[j++];
        }
    }

    while (i <= mid)
        temp[k++] = p[i++];

    while (j <= r)
        temp[k++] = p[j++];

    for (i = l; i <= r; i++)
        p[i] = temp[i];
}

// Count increasing pairs in Y coordinates
long long mergeCount(int l, int r) {
    if (l >= r) return 0;

    int mid = (l + r) / 2;

    long long ans = 0;

    ans += mergeCount(l, mid);
    ans += mergeCount(mid + 1, r);

    int i = l;
    int j = mid + 1;
    int k = l;

    while (i <= mid && j <= r) {
        if (a[i] < a[j]) {
            ans += (r - j + 1);
            b[k++] = a[i++];
        } else {
            b[k++] = a[j++];
        }
    }

    while (i <= mid)
        b[k++] = a[i++];

    while (j <= r)
        b[k++] = a[j++];

    for (i = l; i <= r; i++)
        a[i] = b[i];

    return ans;
}

int main() {
    cin >> n;

    for (int i = 0; i < n; i++) {
        cin >> p[i].x >> p[i].y;
    }

    // Sort by X coordinate
    sortPoints(0, n - 1);

    // Extract Y coordinates
    for (int i = 0; i < n; i++) {
        a[i] = p[i].y;
    }

    // Count valid pairs
    long long answer = mergeCount(0, n - 1);

    cout << answer << endl;

    return 0;
}
