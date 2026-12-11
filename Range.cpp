
#include <iostream>
using namespace std;

const int MAXN = 500005;

int arr[MAXN];
int temp[MAXN];

// Merge two sorted parts
void merge(int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }

    while (i <= mid) {
        temp[k++] = arr[i++];
    }

    while (j <= right) {
        temp[k++] = arr[j++];
    }

    for (int p = left; p <= right; p++) {
        arr[p] = temp[p];
    }
}

// Merge Sort
void mergeSort(int left, int right) {
    if (left >= right)
        return;

    int mid = left + (right - left) / 2;

    mergeSort(left, mid);
    mergeSort(mid + 1, right);

    merge(left, mid, right);
}

// First position where arr[i] >= x
int lowerBound(int n, int x) {
    int left = 0;
    int right = n;

    while (left < right) {
        int mid = left + (right - left) / 2;

        if (arr[mid] < x)
            left = mid + 1;
        else
            right = mid;
    }

    return left;
}

// First position where arr[i] > x
int upperBound(int n, int x) {
    int left = 0;
    int right = n;

    while (left < right) {
        int mid = left + (right - left) / 2;

        if (arr[mid] <= x)
            left = mid + 1;
        else
            right = mid;
    }

    return left;
}

int main() {
    int n, m;

    cin >> n >> m;

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    // Sort the array
    mergeSort(0, n - 1);

    // Process queries
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;

        int L = lowerBound(n, a);
        int R = upperBound(n, b);

        cout << R - L << '\n';
    }

    return 0;
}
