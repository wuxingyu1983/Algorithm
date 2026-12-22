// https://codeforces.com/gym/101741/problem/J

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

const int mod = 1000000007;
const int MAXM = 20;

int dp[16][200000][MAXM];
int mask[200000];
vector<int> vec;
int n, M;

void divi(int l, int r, int lev)
{ // generate dat and mask
    if (l == r || l == r - 1 || l == r - 2 || l == r - 3)
        return;

    int m = (l + r) / 2;

    dp[lev][m][vec[m]] = 1;
    for (int i = m - 1; i >= l; i--)
    {
        for (int j = 0; j < M; j++)
        {
            if (dp[lev][i + 1][j])
            {
                dp[lev][i][j] += dp[lev][i + 1][j];
                dp[lev][i][j] %= mod;
                dp[lev][i][(j + vec[i]) % M] += dp[lev][i + 1][j];
                dp[lev][i][(j + vec[i]) % M] %= mod;
            }
        }

        dp[lev][i][vec[i]] += 1;
    }

    dp[lev][m + 1][vec[m + 1]] = 1;
    for (int i = m + 2; i <= r; i++)
    {
        for (int j = 0; j < M; j++)
        {
            if (dp[lev][i - 1][j])
            {
                dp[lev][i][j] += dp[lev][i - 1][j];
                dp[lev][i][j] %= mod;
                dp[lev][i][(j + vec[i]) % M] += dp[lev][i - 1][j];
                dp[lev][i][(j + vec[i]) % M] %= mod;
            }
        }

        dp[lev][i][vec[i]] += 1;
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
    
    cin >> n >> M;

    vec.resize(n);
    for (int i = 0; i < n; i++)
    {
        cin >> vec[i];
        vec[i] %= M;
    }
   
    divi(0, n - 1, 0);

    int q;
    cin >> q;

    for (int i = 0; i < q; i++)
    {
        int l, r;
        cin >> l >> r;
        l --;
        r --;

        long long ans = 1;

        if (l < r - 3)
        {
            int bits = __builtin_ctz(mask[l] ^ mask[r]);

            long long tmp = (long long)dp[bits][l][0] * (long long)dp[bits][r][0];
            tmp += (long long)dp[bits][l][0];
            tmp += (long long)dp[bits][r][0];
            ans += tmp;
            ans %= mod;

            for (int j = 1; j < M; j++)
            {
                tmp = (long long)dp[bits][l][j] * (long long)dp[bits][r][M - j];
                ans += tmp;
                ans %= mod;
            }
        }
        else
        {
            vector<int> tmp;
            for (int j = l; j <= r; j++)
            {
                int sz = tmp.size();
                for (int l = 0; l < sz; l++)
                {
                    tmp.push_back((tmp[l] + vec[j]) % M);
                    if (0 == (tmp[l] + vec[j]) % M)
                    {
                        ans ++;
                    }
                }

                tmp.push_back(vec[j]);
                if (0 == vec[j])
                {
                    ans ++;
                }
            }
        }

        cout << ans << "\n";
    }

    return 0;
}
