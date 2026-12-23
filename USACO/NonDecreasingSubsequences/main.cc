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

int n, k;
vector<int> x, ls, rs, ans;
int lef[MAXN][MAXK][MAXK], rig[MAXN][MAXK][MAXK];

void divi(int l, int r, vector<int> v)
{
    if (v.size() == 0)
        return;

    if (l == r)
    {
        for (int _ : v)
            ans[_] = x[l];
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
        
 //       lef[i] = min(x[i], lef[i + 1]);
    }

    // init
    for (int i = m + 1; i <= r; i++)
    {
        memset(rig[i], 0, sizeof(rig[i]));
    }

    rig[m + 1][x[m + 1]][x[m + 1]] = 1;
    for (int i = m + 2; i < r + 1; i++)
    {
 //       rig[i] = min(rig[i - 1], x[i]);
    }

    vector<int> todo[2];
    for (int t : v)
    {
        int a = ls[t], b = rs[t];
        if (a <= m && m < b)
        { // we can answer the query immediately
            {
//                ans[t] = min(min(lef[a], x[m]), rig[b]);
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
    }
    
    vector<int> query(q);
	iota(query.begin(), query.end(), 0);

    ans.resize(q);

    divi(0, n - 1, query);

	for (int i = 0; i < q; i++) cout << ans[i] << '\n';

    return 0;
}
