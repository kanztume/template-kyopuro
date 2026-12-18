#include <bits/stdc++.h>
using namespace std;

/* AHC用 グリッド経路探索DFS (再帰 / 時間制限・深さ制限付き)
   計算量: 探索打ち切り時間に依存 (time_limit で制御)

   呼び出し方:
     auto [best_path, best_score] = dfs_ahc(t, p, sy, sx, 1.8, 100);

   使い方:
     1. タイルID盤面 t、得点盤面 p、始点 (sy, sx) を渡す。
     2. 制限時間 time_limit (秒) または深さ上限 max_depth の範囲で、
        同じタイルを踏まずに最も得点が高くなる経路を探す。
     3. 見つかった最良の経路 best_path と合計得点 best_score が返る。

   引数:
     t: タイルID盤面 (同じタイルを2度踏めない判定に使用)
     p: 各マスの得点盤面
     sy, sx: 始点座標 (0-indexed: 行, 列)
     time_limit: 制限時間 (秒) 例: 1.8
     max_depth: 探索する最大手数 (省略時は制限なしに近い 1e9)
*/

pair<vector<pair<int, int>>, long long> dfs_ahc(
    const vector<vector<int>>& t,
    const vector<vector<int>>& p,
    int sy, int sx,
    double time_limit = 1.8,
    int max_depth = 1000000000
) {
    int H = t.size();
    int W = t[0].size();
    const int dy[4] = {-1, 1, 0, 0};
    const int dx[4] = {0, 0, -1, 1};

    // タイルの最大IDを取得して used 配列を確保
    int max_tid = 0;
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            max_tid = max(max_tid, t[i][j]);
        }
    }
    vector<bool> used(max_tid + 1, false);

    vector<pair<int, int>> path;
    vector<pair<int, int>> best_path;
    long long cur_score = 0;
    long long best_score = -1;

    auto start_time = chrono::steady_clock::now();
    int step_cnt = 0;
    bool time_up = false;

    auto elapsed = [&]() -> double {
        auto now = chrono::steady_clock::now();
        return chrono::duration<double>(now - start_time).count();
    };

    // 再帰DFS本体
    function<void(int, int, int)> dfs = [&](int y, int x, int depth) {
        if ((++step_cnt & 1023) == 0) {
            if (elapsed() >= time_limit) time_up = true;
        }
        if (time_up) return;

        // ベストスコアの更新
        if (cur_score > best_score) {
            best_score = cur_score;
            best_path = path;
        }

        if (depth >= max_depth) return;

        for (int d = 0; d < 4; d++) {
            int ny = y + dy[d];
            int nx = x + dx[d];
            if (ny < 0 || ny >= H || nx < 0 || nx >= W) continue;
            if (used[t[ny][nx]]) continue;

            used[t[ny][nx]] = true;
            path.push_back({ny, nx});
            cur_score += p[ny][nx];

            dfs(ny, nx, depth + 1);

            cur_score -= p[ny][nx];
            path.pop_back();
            used[t[ny][nx]] = false;

            if (time_up) return;
        }
    };

    // スタート地点をセットして探索開始
    used[t[sy][sx]] = true;
    path.push_back({sy, sx});
    cur_score = p[sy][sx];

    dfs(sy, sx, 0);

    return {best_path, best_score};
}
