// https://usaco.org/index.php?page=viewproblem2&cpid=997&lang=zh

#include <cmath>
#include <cstdio>
#include <vector>
#include <iostream>
#include <algorithm>
#include <numeric>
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

static const int MAXN = 50001;
static const int MAXK = 21;
static const long long MOD = 1000000007;

int n, k;
vector<int> x, ls, rs;
vector<long long> ans;
int lef[MAXN][MAXK][MAXK], rig[MAXN][MAXK][MAXK];

void divi(int l, int r, vector<int> v)
{
    if (v.size() == 0)
        return;

    if (l == r)
    {
        for (int _ : v)
            ans[_] = 2;
        return;
    }

    int m = (l + r) / 2;

    // init
    for (int i = l; i <= m; i++)
    {
        memset(lef[i], 0, sizeof(lef[i]));
    }

    lef[m][x[m]][x[m]] = 1;
    for (int i = m - 1; i >= l; i--)
    {
        memcpy(lef[i], lef[i + 1], sizeof(lef[i]));
      
        lef[i][x[i]][x[i]] += 1;
        for (int begin = x[i]; begin < MAXK; begin++)
        {
            for (int end = begin; end < MAXK; end++)
            {
                lef[i][x[i]][end] += lef[i + 1][begin][end];
                lef[i][x[i]][end] %= MOD;
            }
        }
    }

    // init
    for (int i = m + 1; i <= r; i++)
    {
        memset(rig[i], 0, sizeof(rig[i]));
    }

    rig[m + 1][x[m + 1]][x[m + 1]] = 1;
    for (int i = m + 2; i < r + 1; i++)
    {
        memcpy(rig[i], rig[i - 1], sizeof(rig[i]));
        
        rig[i][x[i]][x[i]] += 1;
        for (int begin = 1; begin <= x[i]; begin++)
        {
            for (int end = begin; end <= x[i]; end++)
            {
                rig[i][begin][x[i]] += rig[i - 1][begin][end];
                rig[i][begin][x[i]] %= MOD;
            }
        }
    }

    vector<int> todo[2];
    for (int t : v)
    {
        int a = ls[t], b = rs[t];
        if (a <= m && m < b)
        { // we can answer the query immediately
            {
                long long cnt = 1;

                vector<long long> left(MAXK, 0);
                vector<long long> right(MAXK, 0);

                for (int end = 1; end < MAXK; end++)
                {
                    left[end] += left[end - 1];
                    for (int begin = 1; begin <= end; begin++)
                    {
                        if (lef[a][begin][end])
                        {
                            cnt += lef[a][begin][end];
                            cnt %= MOD;
                            left[end] += lef[a][begin][end];
                            left[end] %= MOD;
                        }
                    }
                }

                for (int begin = 1; begin < MAXK; begin++)
                {
                    for (int end = begin; end < MAXK; end++)
                    {
                        if (rig[b][begin][end])
                        {
                            cnt += rig[b][begin][end];
                            cnt %= MOD;
                            right[begin] += rig[b][begin][end];
                            right[begin] %= MOD;
                        }
                    }
                }
                
                for (int i = 1; i < MAXK; i++)
                {
                    cnt += (left[i] * right[i]) % MOD;
                    cnt %= MOD;
                }

                ans[t] = cnt;
            }
            continue;
        }
        // otherwise
        // either [a,b] is contained within [l,m]   -> it's placed into todo[0]
        // or     [a,b] is contained within [m+1,r] -> it's placed into todo[1]
        todo[a > m].push_back(t);
    }

    divi(l, m, todo[0]);
    divi(m + 1, r, todo[1]);
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    freopen("nondec.in", "r", stdin);
    freopen("nondec.out", "w", stdout);
    
    cin >> n >> k;

    x.resize(n);
    for (int i = 0; i < n; i++)
    {
        cin >> x[i];
    }
    
    int q;
    cin >> q;

    ls.resize(q);
    rs.resize(q);

    for (int i = 0; i < q; i++)
    {
        cin >> ls[i] >> rs[i];
        ls[i] --;
        rs[i] --;
    }
    
    vector<int> query(q);
	iota(query.begin(), query.end(), 0);

    ans.resize(q);

    divi(0, n - 1, query);

	for (int i = 0; i < q; i++) cout << ans[i] << '\n';

    return 0;
}
