// https://atcoder.jp/contests/abc309/tasks/abc309_f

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

class Point
{
public:
    int v[3];
    Point() {}
};

template <typename T>
class SegmentTree {
private:
    int n;
    std::vector<T> tree;
    std::vector<T> lazy;
    std::vector<bool> has_lazy; // Tracks if a lazy value is pending

    void push(int node) {
        if (has_lazy[node]) {
            // Pass the assignment value to the left child
            tree[2 * node] = lazy[node];
            lazy[2 * node] = lazy[node];
            has_lazy[2 * node] = true;

            // Pass the assignment value to the right child
            tree[2 * node + 1] = lazy[node];
            lazy[2 * node + 1] = lazy[node];
            has_lazy[2 * node + 1] = true;

            // Clear the lazy flag for the current node
            has_lazy[node] = false;
        }
    }

    void update_range(int node, int start, int end, int l, int r, T val) {
        if (r < start || end < l) {
            return; // No overlap
        }
        if (l <= start && end <= r) {
            // Complete overlap: update node value and mark it lazy
            tree[node] = val;
            lazy[node] = val;
            has_lazy[node] = true;
            return;
        }
        // Partial overlap: push pending updates down, then recurse
        push(node);
        int mid = start + (end - start) / 2;
        update_range(2 * node, start, mid, l, r, val);
        update_range(2 * node + 1, mid + 1, end, l, r, val);
        
        // Merge step: parent maximum is the max of its children
        tree[node] = std::max(tree[2 * node], tree[2 * node + 1]);
    }

    T query_range(int node, int start, int end, int l, int r) {
        if (r < start || end < l) {
            return std::numeric_limits<T>::min(); // No overlap return minimum infinity
        }
        if (l <= start && end <= r) {
            return tree[node]; // Complete overlap
        }
        // Partial overlap: resolve lazy evaluations before moving down
        push(node);
        int mid = start + (end - start) / 2;
        T left_res = query_range(2 * node, start, mid, l, r);
        T right_res = query_range(2 * node + 1, mid + 1, end, l, r);
        
        return std::max(left_res, right_res);
    }

public:
    SegmentTree(int size) {
        n = size;
        tree.assign(4 * n, 0);
        lazy.assign(4 * n, 0);
        has_lazy.assign(4 * n, false);
    }

    void update(int l, int r, T val) {
        update_range(1, 0, n - 1, l, r, val);
    }

    T query(int l, int r) {
        return query_range(1, 0, n - 1, l, r);
    }
};

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> ws(n);
    vector<Point> points(n);
    for (int i = 0; i < n; i++)
    {
        // h, w, d
        cin >> points[i].v[0] >> points[i].v[1] >> points[i].v[2];
        sort(points[i].v, points[i].v + 3);
        ws[i] = points[i].v[1];
    }

    sort(points.begin(), points.end(), [](const Point &a, const Point &b)
         { return a.v[0] < b.v[0]; });

    // 排序、去重
    sort(ws.begin(), ws.end());
    ws.erase(unique(ws.begin(), ws.end()), ws.end());

    for (int i = 0; i < n; i++)
    {
        points[i].v[1] = lower_bound(ws.begin(), ws.end(), points[i].v[1]) - ws.begin();
    }

    string ans = "No";

    int pre = -1;
    SegmentTree<int> seg_tree(ws.size() + 1);
    for (int i = n - 1; i >= 0; i--)
    {
        if (n - 1 == i)
        {
            pre = points[i].v[0];
        }
        else
        {
            if (pre != points[i].v[0])
            {
                for (int j = i + 1; j < n; j++)
                {
                    if (points[j].v[0] != pre)
                    {
                        break;
                    }
                    else
                    {
                        if (seg_tree.query(points[j].v[1], points[j].v[1]) < points[j].v[2])
                        {
                            seg_tree.update(points[j].v[1], points[j].v[1], points[j].v[2]);
                        }
                    }
                }

                pre = points[i].v[0];
            }

            int max_d = seg_tree.query(points[i].v[1] + 1, ws.size());
            if (max_d > points[i].v[2])
            {
                ans = "Yes";
                break;
            }
        }
    }

    cout << ans << "\n";

    return 0;
}
