#include <bits/stdc++.h>
using namespace std;

/* グリッド上の幅優先探索 (BFS - Grid / 最短手数・経路・移動文字列の復元付き)
   計算量: O(H * W)

   呼び出し方:
     auto res = grid_bfs_path([グリッド], [始点r], [始点c], [終点r], [終点c], [壁文字]);
     // res.dist[r][c] に始点から (r, c) までの最短手数が入る（到達不可なら -1）
     if (res.found) {
         // res.path に座標リスト、res.moves に移動文字列が入っている
     }

   使い方:
     1. 2次元盤面（vector<string>）と始点 (sr, sc)、終点 (gr, gc) を渡す。
     2. res.dist に始点からの全マスの最短手数が入る（到達不可・壁は -1）。
     3. res.found が true ならゴール到達可能で、res.path と res.moves に最短経路が入る。

   引数:
     grid: 盤面 vector<string>
     sr, sc: 始点の座標（0-indexed: 行, 列）
     gr, gc: 終点の座標（0-indexed: 行, 列）
     wall: 通行不可の壁を表す文字（省略時は '#'）

   戻り値:
     GridBFSResult:
       - found (bool): ゴールに到達可能かどうか（到達可能なら true）
       - dist (vector<vector<int>>): 各マスの始点からの最短手数（到達不可・壁は -1）
       - path (vector<pair<int, int>>): 通ったマスの座標リスト（スタート〜ゴール）
       - moves (string): 移動文字の文字列（例: "RRDDLU"）

   注意:
     - 移動は上下左右の 4 方向のみ。
     - 前提として make_vec2, in_bounds, DIRS が定義されていること。
     - ゴールに到達できない場合でも dist は計算済みのものを返し、path / moves は空になる。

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
