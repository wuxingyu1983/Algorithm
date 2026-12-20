// https://cses.fi/problemset/task/1665/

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

const int MAXN = 100;
const int MAXX = 5000;
const long long MOD = 1000000007;

// dp[i][j][k]  : j 为未关闭的团队，k 为惩罚值
long long dp[MAXN][MAXN + 1][MAXX + 1];

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x;
    cin >> n >> x;

    vector<int> workers(n);
    for (int i = 0; i < n; i++)
    {
        cin >> workers[i];
    }
    sort(workers.begin(), workers.end());

    // init
    dp[0][0][0] = 1;
    dp[0][1][0] = 1;

    for (int i = 1; i < n; i++)
    {
        for (int j = i; j >= 0; j--)
        {
            for (int k = x; k >= 0; k--)
            {
                if (0 < dp[i - 1][j][k])
                {
                    if (x >= k + j * (workers[i] - workers[i - 1]))
                    {
                        // 自成一队
                        dp[i][j][k + j * (workers[i] - workers[i - 1])] += dp[i - 1][j][k];
                        dp[i][j][k + j * (workers[i] - workers[i - 1])] %= MOD;

                        // 开启一个新团队
                        dp[i][j + 1][k + j * (workers[i] - workers[i - 1])] += dp[i - 1][j][k];
                        dp[i][j + 1][k + j * (workers[i] - workers[i - 1])] %= MOD;

                        if (0 < j)
                        {
                            // 加入一个已有团队并继续保持未闭合
                            dp[i][j][k + j * (workers[i] - workers[i - 1])] += dp[i - 1][j][k];
                            dp[i][j][k + j * (workers[i] - workers[i - 1])] %= MOD;

                            // 加入一个已有团队并将其闭合
                            dp[i][j - 1][k + j * (workers[i] - workers[i - 1])] += dp[i - 1][j][k];
                            dp[i][j - 1][k + j * (workers[i] - workers[i - 1])] %= MOD;
                        }
                    }
                }
            }
        }
    }

    long long ans = 0;

    for (int k = 0; k <= x; k++)
    {
        ans += dp[n - 1][0][k];
        ans %= MOD;
    }

    cout << ans << "\n";

    return 0;
}
