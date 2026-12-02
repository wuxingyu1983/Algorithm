// https://atcoder.jp/contests/abc344/tasks/abc344_c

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

const int MAXX = 300000001;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a;
    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        a.push_back(x);
    }

    vector<int> b;
    int m;
    cin >> m;
    for (int i = 0; i < m; i++)
    {
        int x;
        cin >> x;
        b.push_back(x);
    }

    vector<int> c;
    int l;
    cin >> l;
    for (int i = 0; i < l; i++)
    {
        int x;
        cin >> x;
        c.push_back(x);
    }

    vector<int> offset;
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < l; j++)
        {
            offset.push_back(b[i] + c[j]);
        }
    }

    set<int> dp;
    for (int i = 0; i < offset.size(); i++)
    {
        for (int j = 0; j < n; j++)
        {
            dp.insert(offset[i] + a[j]);
        }
    }

    int q;
    vector<int> qs;
    cin >> q;
    for (int i = 0; i < q; i++)
    {
        int x;
        cin >> x;
        qs.push_back(x);
    }

    for (int i = 0; i < q; i++)
    {
        if (dp.count(qs[i]))
        {
            cout << "Yes\n";
        }
        else
        {
            cout << "No\n";
        }
    }

    return 0;
}
