#include <bits/stdc++.h>
using namespace std;

/* AHC用 グラフ経路探索DFS (再帰 / 時間制限・深さ制限付き)
   計算量: 探索打ち切り時間に依存 (time_limit で制御)

   呼び出し方:
     auto res = graph_dfs_ahc(G, score_node, start, 1.8, 100);
     // res.path に頂点リスト、res.score に合計得点が入る

   使い方:
     1. 隣接リスト G、各頂点の得点 score_node、始点 start を渡す。
     2. 制限時間 time_limit (秒) または深さ上限 max_depth の範囲で、
        同じ頂点を2度通らずに最も得点が高くなる経路を探す。
     3. 見つかった最良の経路 path と合計得点 score が返る。

   URL: https://github.com/kanztume/template-kyopuro
*/

struct GraphDFSResult {
    long long score;
    vector<int> path;
};

GraphDFSResult graph_dfs_ahc(
    const vector<vector<int>>& G,
    const vector<long long>& score_node,
    int start,
    double time_limit = 1.8,
    int max_depth = 1000000000
) {
    int N = G.size();
    vector<bool> used(N, false);

    vector<int> path;
    vector<int> best_path;
    long long cur_score = 0;
    long long best_score = -1;

    auto start_time = chrono::steady_clock::now();
    int step_cnt = 0;
    bool time_up = false;

    auto elapsed = [&]() -> double {
        auto now = chrono::steady_clock::now();
        return chrono::duration<double>(now - start_time).count();
    };

    function<void(int, int)> dfs = [&](int u, int depth) {
        if ((++step_cnt & 1023) == 0) {
            if (elapsed() >= time_limit) time_up = true;
        }
        if (time_up) return;

        if (cur_score > best_score) {
            best_score = cur_score;
            best_path = path;
        }

        if (depth >= max_depth) return;

        for (int v : G[u]) {
            if (used[v]) continue;

            used[v] = true;
            path.push_back(v);
            cur_score += score_node[v];

            dfs(v, depth + 1);

            cur_score -= score_node[v];
            path.pop_back();
            used[v] = false;

            if (time_up) return;
        }
    };

    used[start] = true;
    path.push_back(start);
    cur_score = score_node[start];

    dfs(start, 0);

    return {best_score, best_path};
}
