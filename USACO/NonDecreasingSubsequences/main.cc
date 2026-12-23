// https://usaco.org/index.php?page=viewproblem2&cpid=997&lang=zh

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

vector<int> a, ls, rs;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    a.resize(n);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
    }
    
    int q;
    cin >> q;

    ls.resize(q);
    rs.resize(q);

    for (int i = 0; i < q; i++)
    {
        cin >> ls[i] >> rs[i];
    }
    

    return 0;
}
