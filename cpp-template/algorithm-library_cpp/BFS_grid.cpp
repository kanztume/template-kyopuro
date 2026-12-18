#include <bits/stdc++.h>
using namespace std;

// --- 共通ユーティリティ（make_vec2 / in_bounds / DIRS） ---

// 2次元 vector を作成するヘルパー（初期値 init は省略可）
template <typename T>
vector<vector<T>> make_vec2(int H, int W, T init = T{}) {
    return vector<vector<T>>(H, vector<T>(W, init));
}

// 座標 (r, c) が H×W の盤面内に収まっているか判定
inline bool in_bounds(int r, int c, int H, int W) {
    return 0 <= r && r < H && 0 <= c && c < W;
}

// 上下左右の 4 方向移動（dr, dc, 移動文字）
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

/* グリッド上の幅優先探索 (BFS - Grid / 最短手数・経路・移動文字列の復元付き)
   計算量: O(H * W)

   呼び出し方:
     auto res = grid_bfs_path(grid, sr, sc, gr, gc);
     // res.dist[r][c] に始点から (r, c) までの最短手数が入る（到達不可なら -1）
     if (res.found) {
         // res.path に座標リスト、res.moves に移動文字列が入っている
     }

   URL: https://github.com/kanztume/template-kyopuro
*/

struct GridBFSResult {
    bool found;
    vector<vector<int>> dist;
    vector<pair<int, int>> path;
    string moves;
};

GridBFSResult grid_bfs_path(
    const vector<string>& grid,
    int sr, int sc,
    int gr, int gc,
    char wall = '#'
) {
    int H = grid.size();
    int W = grid[0].size();

    auto dist = make_vec2(H, W, -1);
    auto parent = make_vec2<pair<int, int>>(H, W, {-1, -1});
    auto move_char = make_vec2<char>(H, W, ' ');

    queue<pair<int, int>> que;
    dist[sr][sc] = 0;
    que.push({sr, sc});

    while (!que.empty()) {
        auto [r, c] = que.front();
        que.pop();

        for (auto [dr, dc, ch] : DIRS) {
            int nr = r + dr;
            int nc = c + dc;
            if (!in_bounds(nr, nc, H, W)) continue;
            if (grid[nr][nc] == wall) continue;
            if (dist[nr][nc] != -1) continue;

            dist[nr][nc] = dist[r][c] + 1;
            parent[nr][nc] = {r, c};
            move_char[nr][nc] = ch;
            que.push({nr, nc});
        }
    }

    // ゴールに到達できなかった場合（dist はそのまま返す）
    if (dist[gr][gc] == -1) {
        return {false, dist, {}, ""};
    }

    // ゴールから親をたどって経路を復元
    vector<pair<int, int>> path;
    string moves;
    int r = gr, c = gc;
    while (!(r == sr && c == sc)) {
        path.push_back({r, c});
        moves.push_back(move_char[r][c]);
        auto [pr, pc] = parent[r][c];
        r = pr;
        c = pc;
    }
    path.push_back({sr, sc});

    reverse(path.begin(), path.end());
    reverse(moves.begin(), moves.end());

    return {true, dist, path, moves};
}

/* グラフ上の幅優先探索 (BFS - 隣接リスト / 最短距離・経路復元付き)
   計算量: O(V + E)

   呼び出し方:
     auto res = graph_bfs(G, start, goal);
     // res.dist[v] に start から v までの最短手数が入る（到達不可なら -1）
     if (res.found) {
