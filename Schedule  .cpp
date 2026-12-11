#include <cstdio>
#include <cstring>

struct Task {
    unsigned long long prio; // Use 64-bit to safely check >= 2^32 (1ULL << 32)
    char name[9];
};

// Returns true if task 'a' has strictly higher priority than task 'b'
inline bool isHigherPriority(const Task& a, const Task& b) {
    if (a.prio != b.prio) {
        return a.prio < b.prio;
    }
    return std::strcmp(a.name, b.name) < 0;
}

class MinHeap {
private:
    Task* heap;
    int sz;

    void siftDown(int idx) {
        Task temp = heap[idx];
        while (true) {
            int left = (idx << 1) + 1;
            if (left >= sz) break;

            int best = left;
            int right = left + 1;
            if (right < sz && isHigherPriority(heap[right], heap[left])) {
                best = right;
            }

            if (isHigherPriority(heap[best], temp)) {
                heap[idx] = heap[best];
                idx = best;
            } else {
                break;
            }
        }
        heap[idx] = temp;
    }

    void siftUp(int idx) {
        Task temp = heap[idx];
        while (idx > 0) {
            int parent = (idx - 1) >> 1;
            if (isHigherPriority(temp, heap[parent])) {
                heap[idx] = heap[parent];
                idx = parent;
            } else {
                break;
            }
        }
        heap[idx] = temp;
    }

public:
    MinHeap(int capacity) : sz(0) {
        heap = new Task[capacity + 5];
    }

    ~MinHeap() {
        delete[] heap;
    }

    bool empty() const {
        return sz == 0;
    }

    // Build heap in O(n) time using Floyd's algorithm
    void build(int n) {
        sz = n;
        for (int i = (sz >> 1) - 1; i >= 0; --i) {
            siftDown(i);
        }
    }

    Task* rawArray() {
        return heap;
    }

    Task top() const {
        return heap[0];
    }

    void pop() {
        --sz;
        if (sz > 0) {
            heap[0] = heap[sz];
            siftDown(0);
        }
    }

    // Replace root directly when re-inserting the current task (saves a pop+push)
    void replaceTop(const Task& t) {
        heap[0] = t;
        siftDown(0);
    }
};

int main() {
    // Increase stdio buffer size for fast I/O on up to 4,000,000 lines
    static char inBuf[1 << 20];
    static char outBuf[1 << 20];
    std::setvbuf(stdin, inBuf, _IOFBF, sizeof(inBuf));
    std::setvbuf(stdout, outBuf, _IOFBF, sizeof(outBuf));

    int n, m;
    if (std::scanf("%d %d", &n, &m) != 2) return 0;

    MinHeap pq(n);
    Task* arr = pq.rawArray();

    for (int i = 0; i < n; ++i) {
        std::scanf("%llu %8s", &arr[i].prio, arr[i].name);
    }

    // O(n) heap construction
    pq.build(n);

    const unsigned long long LIMIT = 1ULL << 32; // 4294967296

    for (int step = 0; step < m && !pq.empty(); ++step) {
        Task curr = pq.top();
        std::printf("%s\n", curr.name);

        curr.prio <<= 1; // Multiply priority by 2
        if (curr.prio < LIMIT) {
            pq.replaceTop(curr);
        } else {
            pq.pop();
        }
    }

    return 0;
}
