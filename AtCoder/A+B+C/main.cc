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
bitset<MAXX> a;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        a[x] = 1;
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

    return 0;
}
