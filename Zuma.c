
#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;

    if (s == "-") {
        s = "";
    }

    int n;
    cin >> n;

    for (int i = 0; i < n; i++) {
        int k;
        char c;

        cin >> k >> c;

        // Insert bead at position k
        s.insert(s.begin() + k, c);

        int pos = k;

        // Remove consecutive groups of 3 or more
        while (!s.empty()) {

            int left = pos;
            int right = pos;

            while (left > 0 &&
                   s[left - 1] == s[pos]) {
                left--;
            }

            while (right + 1 < (int)s.size() &&
                   s[right + 1] == s[pos]) {
                right++;
            }

            if (right - left + 1 < 3) {
                break;
            }

            // Erase matching beads
            s.erase(left, right - left + 1);

            if (s.empty()) {
                break;
            }

            // Check chain reaction
            if (left > 0 &&
                left < (int)s.size() &&
                s[left - 1] == s[left]) {
                pos = left;
            } else {
                break;
            }
        }

        // Print result after each insertion
        if (s.empty()) {
            cout << "-" << '\n';
        } else {
            cout << s << '\n';
        }
    }

    return 0;
}
