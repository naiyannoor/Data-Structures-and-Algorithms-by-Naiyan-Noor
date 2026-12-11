
#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int n;
    cin >> n;

    int *pre = new int[n];
    int *post = new int[n];
    int *leftChild = new int[n + 1]();
    int *rightChild = new int[n + 1]();
    int *st = new int[n];

    for (int i = 0; i < n; i++)
        cin >> pre[i];

    for (int i = 0; i < n; i++)
        cin >> post[i];

    // Reconstruct the binary tree
    int top = 0;
    int j = 0;

    st[top++] = pre[0];

    for (int i = 1; i < n; i++) {

        while (top > 0 && st[top - 1] == post[j]) {
            top--;
            j++;
        }

        int parent = st[top - 1];
        int node = pre[i];

        if (leftChild[parent] == 0)
            leftChild[parent] = node;
        else
            rightChild[parent] = node;

        st[top++] = node;
    }

    int root = pre[0];

    delete[] pre;
    delete[] post;

    // Generate inorder traversal
    top = 0;
    int current = root;
    bool first = true;

    while (current != 0 || top > 0) {

        while (current != 0) {
            st[top++] = current;
            current = leftChild[current];
        }

        current = st[--top];

        if (!first)
            cout << " ";

        cout << current;
        first = false;

        current = rightChild[current];
    }

    cout << "\n";

    delete[] leftChild;
    delete[] rightChild;
    delete[] st;

    return 0;
}
