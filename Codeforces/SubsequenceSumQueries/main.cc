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
    if (l == r || l == r - 1 || l == r - 2)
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


    return 0;
}
