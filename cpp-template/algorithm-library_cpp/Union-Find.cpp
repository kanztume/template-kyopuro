// Union-Find（素集合データ構造）単体ライブラリ
#include <bits/stdc++.h>
using namespace std;

/*

URL: https://github.com/kanztume/template-kyopuro
*/
struct UnionFind {
    vector<long long> parent, siz;

    // 初期化: 0 から n-1 までの n 個の要素を用意
    UnionFind(long long n) : parent(n, -1), siz(n, 1) {}

    // 根を求める（経路圧縮）
    long long root(long long x) {
        if (parent[x] == -1) return x;
        return parent[x] = root(parent[x]);
    }

    // x と y が同じグループか判定
    bool same(long long x, long long y) {
        return root(x) == root(y);
    }

    // x と y のグループを合体（すでに同じなら false を返す）
    bool unite(long long x, long long y) {
        long long rx = root(x), ry = root(y);
        if (rx == ry) return false;
        if (siz[rx] < siz[ry]) swap(rx, ry);
        parent[ry] = rx;
        siz[rx] += siz[ry];
        return true;
    }

    // x が属するグループのサイズを返す
    long long size(long long x) {
        return siz[root(x)];
    }
};
