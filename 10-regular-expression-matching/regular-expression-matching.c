#include <stdbool.h>
#include <string.h>

static bool charMatches(char sc, char pc) {
    return pc == '.' || sc == pc;
}

bool isMatch(char* s, char* p) {
    int m = (int)strlen(s);
    int n = (int)strlen(p);

    bool dp[21][21];
    memset(dp, 0, sizeof(dp));

    dp[0][0] = true;

    for (int j = 2; j <= n; j++) {
        if (p[j - 1] == '*') {
            dp[0][j] = dp[0][j - 2];
        }
    }

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (p[j - 1] == '*') {
                bool zeroMatches = dp[i][j - 2];
                bool oneOrMore = charMatches(s[i - 1], p[j - 2]) && dp[i - 1][j];
                dp[i][j] = zeroMatches || oneOrMore;
            } else if (charMatches(s[i - 1], p[j - 1])) {
                dp[i][j] = dp[i - 1][j - 1];
            }
        }
    }

    return dp[m][n];
}