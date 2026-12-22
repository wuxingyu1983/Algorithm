// https://atcoder.jp/contests/abc426/tasks/abc426_g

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

const int MAXC = 500;

long long dp[13][20000][MAXC + 1];
int mask[20000];

vector<int> weights;
vector<long long> values;

void divi(int l, int r, int lev)
{ // generate dat and mask
    if (l == r || l == r - 1 || l == r - 2)
        return;

    int m = (l + r) / 2;

    dp[lev][m][weights[m]] = values[m];
    for (int i = m - 1; i >= l; i--)
    {
        for (int j = MAXC; j > 0; j--)
        {
            if (dp[lev][i + 1][j])
            {
                dp[lev][i][j] = dp[lev][i + 1][j];

                if (MAXC >= j + weights[i])
                {
                    dp[lev][i][j + weights[i]] = max(dp[lev][i + 1][j] + values[i], dp[lev][i][j + weights[i]]);
                }
            }
        }

        dp[lev][i][weights[i]] = max(dp[lev][i][weights[i]], values[i]);
    }

    dp[lev][m + 1][weights[m + 1]] = values[m + 1];
    for (int i = m + 2; i <= r; i++)
    {
        for (int j = MAXC; j > 0; j--)
        {
            if (dp[lev][i - 1][j])
            {
                dp[lev][i][j] = dp[lev][i - 1][j];

                if (MAXC >= j + weights[i])
                {
                    dp[lev][i][j + weights[i]] = max(dp[lev][i - 1][j] + values[i], dp[lev][i][j + weights[i]]);
                }
            }
        }

        dp[lev][i][weights[i]] = max(dp[lev][i][weights[i]], values[i]);
    }

    for (int i = m + 1; i <= r; i++)
        mask[i] ^= (1 << lev);

    divi(l, m, lev + 1);
    divi(m + 1, r, lev + 1);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    weights.resize(n);
    values.resize(n);

    for (int i = 0; i < n; i++)
    {
        cin >> weights[i] >> values[i];
    }
    
    // init
    divi(0, n - 1, 0);

    int q;
    cin >> q;

    for (int i = 0; i < q; i++)
    {
        int l, r, c;
        cin >> l >> r >> c;

        l --;
        r --;

        long long ans = 0;
        if (l == r)
        {
            if (weights[l] <= c)
            {
                ans = values[l];
            }
        }
        else if (l == r - 1)
        {
            if (weights[l] <= c)
            {
                ans = values[l];
            }
            
            if (weights[r] <= c)
            {
                ans = max(values[r],ans );
            }

            if (weights[l] + weights[r] <= c)
            {
                ans = values[l] + values[r];
            }
        }
        else if (l == r - 2)
        {
            vector<int> ws, tmpWs;
            vector<long long> vs, tmpVs;

            for (int j = l; j <= r; j++)
            {
                for (int l = 0; l < ws.size(); l++)
                {
                    if (ws[l] + weights[j] <= c)
                    {
                        ans = max(ans, vs[l] + values[j]);

                        tmpWs.push_back(ws[l] + weights[j]);
                        tmpVs.push_back(vs[l] + values[j]);
                    }
                }

                ws.insert(ws.end(), tmpWs.begin(), tmpWs.end());
                vs.insert(vs.end(), tmpVs.begin(), tmpVs.end());

                if (weights[j] <= c)
                {
                    ans = max(ans, values[j]);

                    ws.push_back(weights[j]);
                    vs.push_back(values[j]);
                }
            }
        }
        else
        {
            int bits = __builtin_ctz(mask[l] ^ mask[r]);

            vector<long long> maxL(c + 1, 0);
            vector<long long> maxR(c + 1, 0);

            for (int j = 1; j <= c; j++)
            {
                maxL[j] = max(maxL[j - 1], dp[bits][l][j]);
                maxR[j] = max(maxR[j - 1], dp[bits][r][j]);
            }

            for (int j = 0; j <= c; j++)
            {
                ans = max(ans, maxL[j] + maxR[c - j]);
            }
        }

        cout << ans << "\n";
    }

    return 0;
}
