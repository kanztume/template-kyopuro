#include <bits/stdc++.h>
using namespace std;

/* グラフ上の幅優先探索 (BFS - 隣接リスト / 最短距離・経路復元付き)
   計算量: O(V + E)

   呼び出し方:
     auto res = graph_bfs(G, start, goal);
     // res.dist[v] に start から v までの最短手数が入る（到達不可なら -1）
     if (res.found) {
         // res.path に start から goal までの頂点リストが入っている
     }

   URL: https://github.com/kanztume/template-kyopuro
*/

struct GraphBFSResult {
    bool found;
    vector<int> dist;
    vector<int> path;
};

GraphBFSResult graph_bfs(
    const vector<vector<int>>& G,
    int start,
    int goal
) {
    int N = G.size();
    vector<int> dist(N, -1);
    vector<int> parent(N, -1);
    queue<int> que;

    dist[start] = 0;
    que.push(start);

    while (!que.empty()) {
        int u = que.front();
        que.pop();

        for (int v : G[u]) {
            if (dist[v] != -1) continue;
            dist[v] = dist[u] + 1;
            parent[v] = u;
            que.push(v);
        }
    }

    if (dist[goal] == -1) {
        return {false, dist, {}};
    }

    vector<int> path;
    for (int v = goal; v != -1; v = parent[v]) {
        path.push_back(v);
    }
    reverse(path.begin(), path.end());

    return {true, dist, path};
}
