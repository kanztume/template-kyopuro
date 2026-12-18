#include <bits/stdc++.h>
using namespace std;

/* グラフ上の深さ優先探索 (DFS - Graph / 非再帰) 計算量: O(V + E)
   呼び出し方:
     auto [visited, order] = dfs_graph([頂点数], [隣接リスト], [始点]);

   使い方:
     1. 1-indexed ならサイズ N+1、0-indexed ならサイズ N の隣接リスト G を渡す。
     2. 始点から到達可能な頂点は visited[i] == true になっている。
     3. 訪問順が不要な場合は visited だけ使えばよい。

   引数:
     N: グラフの頂点数（1-indexed の場合は N + 1 を渡す）
     G: 隣接リスト vector<vector<int>>
     start: 探索を開始する始点

   戻り値:
     pair<vector<bool>, vector<int>>:
       - first (visited): 始点から到達可能かどうか（到達可能なら true）
       - second (order): 頂点を訪問した順番の配列

   注意:
     - スタックオーバーフローを防ぐため、非再帰（stack）で実装している。
     - 1-indexed の頂点番号（1 〜 N）を使う場合は、引数 N に「N + 1」を渡すこと！
     - 最短経路（手数の最小化）を求めたい場合は DFS ではなく BFS を使うこと。

   URL: https://github.com/kanztume/template-kyopuro
*/

pair<vector<bool>, vector<int>> dfs_graph(int N, const vector<vector<int>>& G, int start) {
    vector<bool> visited(N, false);
    vector<int> order;
    stack<int> st;

    st.push(start);

    while (!st.empty()) {
        int cur = st.top();
        st.pop();

        if (visited[cur]) continue; // 訪問済みならスキップ
        visited[cur] = true;
        order.push_back(cur);

        // 番号が小さい順から探索したい場合は逆順で push する
        for (int i = (int)G[cur].size() - 1; i >= 0; i--) {
            int nxt = G[cur][i];
            if (!visited[nxt]) {
                st.push(nxt);
            }
        }
    }

    return {visited, order};
}
