#include <cstdio>
#include <cstdlib>
#include "temperature.h"

const int MAXN = 50005;

struct Station {
    int x, y;
    long long temp;
};

struct KDNode {
    int x, y;
    long long temp;
    int minX, maxX, minY, maxY;
    long long sum;
    int cnt;
    int left, right;
};

Station stations[MAXN];
KDNode tree[MAXN];
int nodeCount = 0;

inline int minVal(int a, int b) { return a < b ? a : b; }
inline int maxVal(int a, int b) { return a > b ? a : b; }

inline void swapStation(Station &a, Station &b) {
    Station t = a;
    a = b;
    b = t;
}

// X-axis (dim == 0) অথবা Y-axis (dim == 1) অনুযায়ী তুলনা
inline bool cmpStation(const Station &a, const Station &b, int dim) {
    if (dim == 0) {
        return (a.x != b.x) ? (a.x < b.x) : (a.y < b.y);
    } else {
        return (a.y != b.y) ? (a.y < b.y) : (a.x < b.x);
    }
}

// Safe nth_element (Quickselect)
void nthElement(int l, int r, int k, int dim) {
    while (l < r) {
        int i = l, j = r;
        Station pivot = stations[(l + r) >> 1];
        while (i <= j) {
            while (cmpStation(stations[i], pivot, dim)) i++;
            while (cmpStation(pivot, stations[j], dim)) j--;
            if (i <= j) {
                swapStation(stations[i], stations[j]);
                i++;
                j--;
            }
        }
        if (k <= j) r = j;
        else if (k >= i) l = i;
        else break;
    }
}

void pushUp(int u) {
    int lc = tree[u].left;
    int rc = tree[u].right;

    tree[u].minX = tree[u].maxX = tree[u].x;
    tree[u].minY = tree[u].maxY = tree[u].y;
    tree[u].sum = tree[u].temp;
    tree[u].cnt = 1;

    if (lc != -1) {
        tree[u].minX = minVal(tree[u].minX, tree[lc].minX);
        tree[u].maxX = maxVal(tree[u].maxX, tree[lc].maxX);
        tree[u].minY = minVal(tree[u].minY, tree[lc].minY);
        tree[u].maxY = maxVal(tree[u].maxY, tree[lc].maxY);
        tree[u].sum += tree[lc].sum;
        tree[u].cnt += tree[lc].cnt;
    }
    if (rc != -1) {
        tree[u].minX = minVal(tree[u].minX, tree[rc].minX);
        tree[u].maxX = maxVal(tree[u].maxX, tree[rc].maxX);
        tree[u].minY = minVal(tree[u].minY, tree[rc].minY);
        tree[u].maxY = maxVal(tree[u].maxY, tree[rc].maxY);
        tree[u].sum += tree[rc].sum;
        tree[u].cnt += tree[rc].cnt;
    }
}

int buildKDTree(int l, int r, int dim) {
    if (l > r) return -1;
    int mid = (l + r) >> 1;
    nthElement(l, r, mid, dim);

    int u = nodeCount++;
    tree[u].x = stations[mid].x;
    tree[u].y = stations[mid].y;
    tree[u].temp = stations[mid].temp;
    tree[u].left = buildKDTree(l, mid - 1, dim ^ 1);
    tree[u].right = buildKDTree(mid + 1, r, dim ^ 1);

    pushUp(u);
    return u;
}

long long querySum;
int queryCnt;
int qx1, qy1, qx2, qy2;

void queryKDTree(int u) {
    if (u == -1) return;

    // 1. Query রেক্ট্যাঙ্গেলের সম্পূর্ণ বাইরে থাকলে
    if (tree[u].maxX < qx1 || tree[u].minX > qx2 ||
        tree[u].maxY < qy1 || tree[u].minY > qy2) {
        return;
    }

    // 2. Query রেক্ট্যাঙ্গেলের সম্পূর্ণ ভেতরে থাকলে
    if (tree[u].minX >= qx1 && tree[u].maxX <= qx2 &&
        tree[u].minY >= qy1 && tree[u].maxY <= qy2) {
        querySum += tree[u].sum;
        queryCnt += tree[u].cnt;
        return;
    }

    // 3. আংশিক ওভারল্যাপ করলে বর্তমান স্টেশন চেক করে দুই চাইল্ডে যাওয়া
    if (tree[u].x >= qx1 && tree[u].x <= qx2 &&
        tree[u].y >= qy1 && tree[u].y <= qy2) {
        querySum += tree[u].temp;
        queryCnt += 1;
    }

    queryKDTree(tree[u].left);
    queryKDTree(tree[u].right);
}

int main() {
    int n = GetNumOfStation();
    for (int i = 0; i < n; ++i) {
        int x, y, t;
        GetStationInfo(i, &x, &y, &t);
        stations[i].x = x;
        stations[i].y = y;
        stations[i].temp = (long long)t;
    }

    int root = (n > 0) ? buildKDTree(0, n - 1, 0) : -1;

    while (GetQuery(&qx1, &qy1, &qx2, &qy2)) {
        if (root == -1) {
            Response(0);
            continue;
        }
        querySum = 0;
        queryCnt = 0;
        queryKDTree(root);

        if (queryCnt == 0) {
            Response(0);
        } else {
            // Truncate towards zero (C++ integer division naturally truncates towards 0)
            Response((int)(querySum / queryCnt));
        }
    }

    return 0;
}
