#include <cstdio>
#include <cstring>

using namespace std;

const int MAXN = 100005;

char s1[MAXN];
char s2[MAXN];
char doubled[2 * MAXN];
int lps[MAXN];

void computeLPS(const char* pat, int m) {
    int len = 0;
    lps[0] = 0;
    int i = 1;
    while (i < m) {
        if (pat[i] == pat[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) {
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }
}

bool kmpSearch(const char* txt, int n, const char* pat, int m) {
    if (m == 0) return true;
    if (n < m) return false;

    computeLPS(pat, m);

    int i = 0;
    int j = 0;
    while (i < n) {
        if (txt[i] == pat[j]) {
            i++;
            j++;
            if (j == m) {
                return true;
            }
        } else {
            if (j != 0) {
                j = lps[j - 1];
            } else {
                i++;
            }
        }
    }
    return false;
}

int main() {
    // Read string pairs directly until End of File (EOF)
    while (scanf("%s %s", s1, s2) == 2) {
        int len1 = (int)strlen(s1);
        int len2 = (int)strlen(s2);

        if (len1 != len2) {
            printf("NO\n");
            continue;
        }

        // First (2 * len1 - 1) characters of (s1 + s1) contain all valid cyclic shifts
        int dblLen = 2 * len1 - 1;
        for (int k = 0; k < dblLen; k++) {
            doubled[k] = s1[k % len1];
        }
        doubled[dblLen] = '\0';

        if (kmpSearch(doubled, dblLen, s2, len2)) {
            printf("YES\n");
        } else {
            printf("NO\n");
        }
    }
    return 0;
}
