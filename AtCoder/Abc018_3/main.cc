// https://atcoder.jp/contests/abc018/tasks/abc018_3?lang=en

#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
#include <stdio.h>
#include <string.h>
#include <iostream>
#include <fstream>
#include <set>
#include <queue>
#include <stack>
#include <unordered_set>
#include <unordered_map>
#include <map>
#include <deque>
#include <bitset>

using namespace std;

const int MAXRC = 500;
int dp[MAXRC + MAXRC + 5][MAXRC + MAXRC + 5];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int r, c, k;
    cin >> r >> c >> k;

    vector<string> s(r);
    for (int i = 0; i < r; i++)
    {
        cin >> s[i];
    }

    int offset = r;

    for (int y = 1; y <= r; y++)
    {
        for (int x = 1; x <= c; x++)
        {
            if ('x' == s[y - 1][x - 1])
            {
                dp[x + y][x - y + offset] = 1;
            }
        }
    }

    for (int i = 0; i <= r + c; i++)
    {
        for (int j = 0; j <= r + c; j++)
        {
            if (0 < i)
            {
                dp[i][j] += dp[i - 1][j];
            }

            if (0 < j)
            {
                dp[i][j] += dp[i][j - 1];
            }

            if (0 < i && 0 < j)
            {
                dp[i][j] -= dp[i - 1][j - 1];
            }
        }
    }

    int ans = 0;

    for (int y = k; y <= r - k + 1; y++)
    {
        for (int x = k; x <= c - k + 1; x++)
        {
            int maxP = x + k - 1 + y;
            int maxQ = x + k - 1 - y + offset;

            int minP = x - (k - 1) + y;
            int minQ = x - (k - 1) - y + offset;

            int cnt = dp[maxP][maxQ];

            if (0 < minQ)
            {
                cnt -= dp[maxP][minQ - 1];
            }

            if (0 < minP)
            {
                cnt -= dp[minP - 1][maxQ];
            }

            if (0 < minP && 0 < minQ)
            {
                cnt += dp[minP - 1][minQ - 1];
            }

            if (0 == cnt)
            {
                ans++;
            }
        }
    }

    cout << ans << "\n";

    return 0;
}
