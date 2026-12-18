#include <bits/stdc++.h>
using namespace std;

/* グラフ上のダイクストラ法 (Dijkstra - 隣接リスト / 最短距離・経路復元付き)
   計算量: O((V + E) log V)

   呼び出し方:
     // G[u] に {行き先頂点 v, 辺の重み cost} を入れておく
     auto res = graph_dijkstra(G, start, goal);
     // res.dist[v] に start から v までの最小コストが入る（到達不可なら INF）
     if (res.found) {
         // res.path に start から goal までの頂点リストが入っている
     }

   使い方:
     1. 辺に重み（距離・時間・コストなど、0以上）があるグラフ G を渡す。
     2. 負の重みがある辺には使えないので注意。
     3. res.found が true ならゴール到達可能で、res.path に最短経路が入る。

   引数:
     G: 重み付きグラフの隣接リスト vector<vector<Edge>> (0-indexed, サイズ N)
     start: 始点の頂点番号
     goal: 終点の頂点番号

   戻り値:
     DijkstraResult:
       - found (bool): ゴールに到達可能かどうか
       - dist (vector<long long>): 各頂点への最小コスト (到達不可は INF = 1e18)
       - path (vector<int>): 始点から終点までの最短経路の頂点リスト

   URL: https://github.com/kanztume/template-kyopuro
*/

struct Edge {
    int to;
    long long cost;
};

struct DijkstraResult {
    bool found;
    vector<long long> dist;
    vector<int> path;
};

DijkstraResult graph_dijkstra(
    const vector<vector<Edge>>& G,
    int start,
    int goal
) {
    const long long INF = (1LL << 60);
    int N = G.size();
    vector<long long> dist(N, INF);
    vector<int> parent(N, -1);

    // {距離, 頂点} を小さい順に取り出す優先度付きキュー
    using P = pair<long long, int>;
    priority_queue<P, vector<P>, greater<P>> pq;

    dist[start] = 0;
    pq.push({0, start});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        // 既にもっと短い距離で更新済みならスキップ
        if (d > dist[u]) continue;

        for (auto [v, cost] : G[u]) {
            if (dist[u] + cost < dist[v]) {
                dist[v] = dist[u] + cost;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    if (dist[goal] == INF) {
        return {false, dist, {}};
    }

    vector<int> path;
    for (int v = goal; v != -1; v = parent[v]) {
        path.push_back(v);
    }
    reverse(path.begin(), path.end());

    return {true, dist, path};
}
