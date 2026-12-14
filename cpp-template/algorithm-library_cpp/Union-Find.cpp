#include <bits/stdc++.h>
using namespace std;

/* 素集合データ構造 (Union-Find / Disjoint Set Union) 計算量: O(α(N))（ほぼ O(1)）
   呼び出し方:
     UnionFind uf([要素数N]);
     uf.unite([要素x], [要素y]);
     uf.same([要素x], [要素y]);
     uf.size([要素x]);
     uf.root([要素x]);

   使い方:
     1. 要素数 N で宣言する（0 から N-1 までの N 個の独立したグループが作られる）。
     2. uf.unite(x, y) で x と y が属するグループを合体する。
     3. uf.same(x, y) で x と y が同じグループに属しているか（true / false）を判定する。
     4. uf.size(x) で x が属するグループの要素数を取得する。
     5. 全体のグループ数（連結成分数）を知りたいときは、0 <= i < N で uf.root(i) == i となる個数を数える。

   引数:
     n (コンストラクタ): 管理する要素の総数（0-indexed で 0 〜 n-1）
     x, y: 操作対象の要素番号（0-indexed）

   戻り値:
     root(x) [long long]: x が属するグループの根（リーダー）の番号
     same(x, y) [bool]: x と y が同じグループなら true、異なるなら false
     unite(x, y) [bool]: 合体に成功したら true、すでに同じグループだった場合は false
     size(x) [long long]: x が属するグループ全体の要素数

   注意:
     - 要素番号は必ず「0-indexed（0 〜 N-1）」で渡すこと（1-indexed 入力なら -1 する）。
     - 一度 unite でつないだグループを「切り離す（削除する）」操作には対応していない。
     - 閉路（サイクル）検出に使う場合は、uf.unite(x, y) を呼ぶ前に uf.same(x, y) が true か確認する。
    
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
