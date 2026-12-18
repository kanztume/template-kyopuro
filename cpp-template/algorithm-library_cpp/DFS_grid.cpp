#include <bits/stdc++.h>
using namespace std;

/* グリッド上の深さ優先探索 (DFS - Grid / 非再帰) 計算量: O(H * W)
   呼び出し方:
     auto [visited, count] = dfs_grid([グリッド], [始点y], [始点x], [壁文字]);

   使い方:
     1. 2次元盤面（vector<string>）とスタート座標 (sy, sx) を渡す。
     2. 始点から到達可能なマスは visited[y][x] == true になっている。
     3. 連結成分の面積（到達可能なマス数）は count に入る。

   引数:
     grid: 盤面 vector<string>
     sy, sx: 探索を開始する始点の座標（0-indexed: 行, 列）
     wall: 通行不可の壁を表す文字（省略時は '#'）

   戻り値:
     pair<vector<vector<bool>>, int>:
       - first (visited): 始点から到達可能かどうか（到達可能なら true）
       - second (count): 始点から到達可能なマスの合計数（始点が壁なら 0）

   注意:
     - 移動は上下左右の 4 方向のみ。斜め移動が必要な場合は dy, dx を 8 方向に変更すること。
     - スタックオーバーフローを防ぐため、非再帰（stack）で実装している。
     - 最短距離を求めたい場合は DFS ではなく BFS を使うこと。

   URL: https://github.com/kanztume/template-kyopuro
*/

pair<vector<vector<bool>>, int> dfs_grid(const vector<string>& grid, int sy, int sx, char wall = '#') {
    int H = grid.size();
    int W = grid[0].size();
    vector<vector<bool>> visited(H, vector<bool>(W, false));

    if (sy < 0 || sy >= H || sx < 0 || sx >= W || grid[sy][sx] == wall) {
        return {visited, 0};
    }

    const int dy[4] = {-1, 1, 0, 0};
    const int dx[4] = {0, 0, -1, 1};

    stack<pair<int, int>> st;
    visited[sy][sx] = true;
    st.push({sy, sx});
    int count = 1;

    while (!st.empty()) {
        auto [y, x] = st.top();
        st.pop();

        for (int d = 0; d < 4; d++) {
            int ny = y + dy[d];
            int nx = x + dx[d];
            if (ny < 0 || ny >= H || nx < 0 || nx >= W) continue;
            if (visited[ny][nx] || grid[ny][nx] == wall) continue;
            visited[ny][nx] = true;
            st.push({ny, nx});
            count++;
        }
    }

    return {visited, count};
}
