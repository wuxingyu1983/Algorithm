// https://codeforces.com/contest/232/problem/E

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

static const int MAXPQ = 1000;
static const int offsetQ = 500;

vector<int> p1s, q1s, p2s, q2s;
vector<string> ans;
char table[MAXPQ][MAXPQ];
vector<vector<bitset<MAXPQ>>> dp(MAXPQ, vector<bitset<MAXPQ>>(MAXPQ));

void divi(int l, int r, vector<int> v)
{
    if (v.size() == 0)
        return;

    if (l == r)
    {
        for (int t : v)
        {
            int p = p1s[t], q = q1s[t];
            if (table[p][q])
            {
                ans[t] = "Yes";
            }
            else
            {
                ans[t] = "No";
            }
        }
        return;
    }

    int m = (l + r) / 2;

    bool skip = true;
    for (int t : v)
    {
        int a = p1s[t], b = p2s[t];
        if (a <= m && m < b)
        {
            skip = false;
            break;
        }
    }

    if (false == skip)
    {
        // init
        for (int i = 0; i < MAXPQ; i++)
        {
            dp[m][i].reset();
            if (table[m][i])
            {
                dp[m][i][i] = 1;
            }
        }

        for (int i = m - 1; i >= l; i--)
        {
            for (int j = 0; j < MAXPQ; j++)
            {
                if (table[i][j])
                {
                    dp[i][j].reset();
                    if (j + 1 < MAXPQ)
                    {
                        dp[i][j] |= dp[i + 1][j + 1];
                    }

                    if (0 < j)
                    {
                        dp[i][j] |= dp[i + 1][j - 1];
                    }
                }
            }
        }

        for (int i = m + 1; i <= r; i++)
        {
            for (int j = 0; j < MAXPQ; j++)
            {
                if (table[i][j])
                {
                    dp[i][j].reset();
                    if (j + 1 < MAXPQ)
                    {
                        dp[i][j] |= dp[i - 1][j + 1];
                    }

                    if (0 < j)
                    {
                        dp[i][j] |= dp[i - 1][j - 1];
                    }
                }
            }
        }
    }

    vector<int> todo[2];
    for (int t : v)
    {
        int a = p1s[t], b = p2s[t];
        if (a <= m && m < b)
        { // we can answer the query immediately
            {
                int q1 = q1s[t];
                int q2 = q2s[t];

                if ((dp[a][q1] & dp[b][q2]).any())
                {
                    ans[t] = "Yes";
                }
                else
                {
                    ans[t] = "No";
                }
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
    

    int n, m;
    cin >> n >> m;

    for (int row = 0; row < n; row++)
    {
        string str;
        cin >> str;

        for (int col = 0; col < m; col++)
        {
            if ('.' == str.at(col))
            {
                int p = row + col;
                int q = row - col + offsetQ;

                table[p][q] = 1;
            }
        }
    }
    
    int q;
    cin >> q;

    ans.resize(q);
    vector<int> query;
    
    for (int i = 0; i < q; i++)
    {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        x1--;
        y1--;
        x2--;
        y2--;

        int p1, q1, p2, q2;
        p1 = x1 + y1;
        q1 = x1 - y1 + offsetQ;
        p2 = x2 + y2;
        q2 = x2 - y2 + offsetQ;

        p1s.push_back(p1);
        q1s.push_back(q1);
        p2s.push_back(p2);
        q2s.push_back(q2);

        if (x1 > x2 || y1 > y2)
        {
            ans[i] = "No";
        }
        else
        {
            if (x1 == x2 && y1 == y2)
            {
                if (table[p1][q1])
                {
                    ans[i] = "Yes";
                }
                else
                {
                    ans[i] = "No";
                }
            }
            else if (1 == x2 - x1 + y2 - y1)
            {
                if (table[p1][q1] && table[p2][q2])
                {
                    ans[i] = "Yes";
                }
                else
                {
                    ans[i] = "No";
                }
            }
            else
            {
                query.push_back(i);
            }
        }
    }

    divi(0, n + m - 2, query);

	for (int i = 0; i < q; i++) cout << ans[i] << '\n';

    return 0;
}
