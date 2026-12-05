// https://atcoder.jp/contests/ABC215/tasks/abc215_f?lang=en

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
    long long x, y;
    Point(long long _x, long long _y) : x(_x), y(_y) {}
    Point() : x(0), y(0) {}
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

    vector<Point> points(n);
    for (int i = 0; i < n; i++)
    {
        long long x, y;
        cin >> x >> y;
        points[i] = Point(x, y);
    }

    long long d = 0;

    {
        sort(points.begin(), points.end(), [](const Point &a, const Point &b)
             { return a.x < b.x; });

        SegmentTree<long long> seg_tree1(n); // max
        SegmentTree<long long> seg_tree2(n); // min

        for (int i = 0; i < n; i++)
        {
            seg_tree1.update(i, i, points[i].y);
            seg_tree2.update(i, i, 0 - points[i].y);
        }

        for (int i = 0; i < n; i++)
        {
            auto it = upper_bound(points.begin(), points.end(), Point(points[i].x + d, 0), [](const Point &a, const Point &b)
                                  { return a.x < b.x; });
            while (it != points.end())
            {
                int j = it - points.begin();
                long long max_y = seg_tree1.query(j, n - 1);
                long long min_y = 0 - seg_tree2.query(j, n - 1);
                if ((it->x - points[i].x) <= abs(max_y - points[i].y) || (it->x - points[i].x) <= abs(points[i].y - min_y))
                {
                    d = it->x - points[i].x;
                    it = upper_bound(points.begin(), points.end(), Point(points[i].x + d, 0), [](const Point &a, const Point &b)
                                     { return a.x < b.x; });
                }
                else
                {
                    break;
                }
            }
        }
    }
    
    {
        sort(points.begin(), points.end(), [](const Point &a, const Point &b)
             { return a.y < b.y; });

        SegmentTree<long long> seg_tree1(n); // max
        SegmentTree<long long> seg_tree2(n); // min

        for (int i = 0; i < n; i++)
        {
            seg_tree1.update(i, i, points[i].x);
            seg_tree2.update(i, i, 0 - points[i].x);
        }

        for (int i = 0; i < n; i++)
        {
            auto it = upper_bound(points.begin(), points.end(), Point(0, points[i].y + d), [](const Point &a, const Point &b)
                                  { return a.y < b.y; });
            while (it != points.end())
            {
                int j = it - points.begin();
                long long max_x = seg_tree1.query(j, n - 1);
                long long min_x = 0 - seg_tree2.query(j, n - 1);
                if ((it->y - points[i].y) <= abs(max_x - points[i].x) || (it->y - points[i].y) <= abs(points[i].x - min_x))
                {
                    d = it->y - points[i].y;
                    it = upper_bound(points.begin(), points.end(), Point(0, points[i].y + d), [](const Point &a, const Point &b)
                                     { return a.y < b.y; });
                }
                else
                {
                    break;
                }
            }
        }
    }

    cout << d << "\n";

    return 0;
}
