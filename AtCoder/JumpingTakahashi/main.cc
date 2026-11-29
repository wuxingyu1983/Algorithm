// https://atcoder.jp/contests/adt_all_20260615_1/tasks/abc240_c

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

const int MAXX = 10001;
bitset<MAXX> dp;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, x;
    cin >> n >> x;

    dp[0] = 1;

    for (int i = 0; i < n; i++)
    {
        int a, b;
        cin >> a >> b;

        dp = (dp << a) | (dp << b);
    }

    if (dp[x])
    {
        cout << "Yes\n";
    }
    else
    {
        cout << "No\n";
    }

    return 0;
}
