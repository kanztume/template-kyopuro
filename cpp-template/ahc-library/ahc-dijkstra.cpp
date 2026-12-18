struct DijkstraResult {
    bool found;
    long long cost;
    vector<int> path; // スタートからゴールまでの頂点番号のリスト
};

// G[u] = { {次の頂点v, 辺のコストw}, ... }
DijkstraResult graph_dijkstra_path(
    const vector<vector<pair<int, long long>>>& G,
    int start,
    int goal
) {
    const long long INF = 4e18;
    int N = G.size();
    vector<long long> dist(N, INF);
    vector<int> parent(N, -1);

    // (距離, 頂点番号) の昇順優先度付きキュー
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        auto [d, v] = pq.top();
        pq.pop();

        if (d > dist[v]) continue; // 古い情報ならスキップ
        if (v == goal) break;      // ゴールに確定したら終了

        for (auto [nv, w] : G[v]) {
            long long nd = d + w;
            if (nd < dist[nv]) {
                dist[nv] = nd;
                parent[nv] = v;
                pq.push({nd, nv});
            }
        }
    }

    if (dist[goal] == INF) {
        return {false, -1, {}};
    }

    // ゴールから親をたどって経路を復元
    vector<int> path;
    for (int v = goal; v != -1; v = parent[v]) {
        path.push_back(v);
    }
    reverse(path.begin(), path.end());

    return {true, dist[goal], path};
}
