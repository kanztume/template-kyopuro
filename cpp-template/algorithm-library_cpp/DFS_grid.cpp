#include <bits/stdc++.h>
using namespace std;

// --- 共通ユーティリティ（in_bounds / DIRS） ---

inline bool in_bounds(int r, int c, int H, int W) {
    return 0 <= r && r < H && 0 <= c && c < W;
}

struct Dir {
    int dr;
    int dc;
    char ch;
};
const Dir DIRS[4] = {
    {-1,  0, 'U'},
    { 1,  0, 'D'},
    { 0, -1, 'L'},
    { 0,  1, 'R'}
};

/* AHC用 グリッド経路探索DFS (再帰 / 時間制限・深さ制限付き)
   計算量: 探索打ち切り時間に依存 (time_limit で制御)

   呼び出し方:
     auto res = dfs_ahc(t, p, sy, sx, 1.8, 100);
     // res.path に座標リスト、res.score に合計得点、res.moves に移動文字列が入る

   使い方:
     1. タイルID盤面 t、得点盤面 p、始点 (sy, sx) を渡す。
     2. 制限時間 time_limit (秒) または深さ上限 max_depth の範囲で、
        同じタイルを踏まずに最も得点が高くなる経路を探す。
     3. 見つかった最良の経路 path、合計得点 score、移動文字列 moves が返る。

   URL: https://github.com/kanztume/template-kyopuro
*/

struct GridDFSResult {
    long long score;
    vector<pair<int, int>> path;
    string moves;
};

GridDFSResult dfs_ahc(
    const vector<vector<int>>& t,
    const vector<vector<int>>& p,
    int sy, int sx,
    double time_limit = 1.8,
    int max_depth = 1000000000
) {
    int H = t.size();
    int W = t[0].size();

    int max_tid = 0;
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            max_tid = max(max_tid, t[i][j]);
        }
    }
    vector<bool> used(max_tid + 1, false);

    vector<pair<int, int>> path;
    vector<pair<int, int>> best_path;
    string moves;
    string best_moves;
    long long cur_score = 0;
    long long best_score = -1;

    auto start_time = chrono::steady_clock::now();
    int step_cnt = 0;
    bool time_up = false;

    auto elapsed = [&]() -> double {
        auto now = chrono::steady_clock::now();
        return chrono::duration<double>(now - start_time).count();
    };

    function<void(int, int, int)> dfs = [&](int r, int c, int depth) {
        if ((++step_cnt & 1023) == 0) {
            if (elapsed() >= time_limit) time_up = true;
        }
        if (time_up) return;

        if (cur_score > best_score) {
            best_score = cur_score;
            best_path = path;
            best_moves = moves;
        }

        if (depth >= max_depth) return;

        for (auto [dr, dc, ch] : DIRS) {
            int nr = r + dr;
            int nc = c + dc;
            if (!in_bounds(nr, nc, H, W)) continue;
            if (used[t[nr][nc]]) continue;

            used[t[nr][nc]] = true;
            path.push_back({nr, nc});
            moves.push_back(ch);
            cur_score += p[nr][nc];

            dfs(nr, nc, depth + 1);

            cur_score -= p[nr][nc];
            moves.pop_back();
            path.pop_back();
            used[t[nr][nc]] = false;

            if (time_up) return;
        }
    };

    used[t[sy][sx]] = true;
    path.push_back({sy, sx});
    cur_score = p[sy][sx];

    dfs(sy, sx, 0);

    return {best_score, best_path, best_moves};
}
