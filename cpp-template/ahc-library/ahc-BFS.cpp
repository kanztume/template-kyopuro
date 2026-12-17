// 戻り値: {到達可能か, 通ったマスの座標リスト(スタート〜ゴール), 移動文字の文字列(例: "RRDDLU")}
struct GridBFSResult {
    bool found;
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

        if (r == gr && c == gc) break; // ゴールに到達したら終了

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

    // ゴールに到達できなかった場合
    if (dist[gr][gc] == -1) {
        return {false, {}, ""};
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

    return {true, path, moves};
}
