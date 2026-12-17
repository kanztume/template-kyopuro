#URL:https://github.com/kanztume/template-kyopuro
from collections import deque

def bfs_graph(start, adj):
    """
    重みなしグラフのBFS（幅優先探索）
    start: スタート頂点 (0 ~ N-1)
    adj: 隣接リスト (例: adj[u] = [v1, v2, ...])
    戻り値: (dist, parent)
      dist[v]: startからvへの最短手数（到達不可なら -1）
      parent[v]: 最短経路におけるvの1つ前の頂点（復元用）
    """
    N = len(adj)
    dist = [-1] * N
    parent = [-1] * N
    
    dist[start] = 0
    q = deque([start])
    
    while q:
        u = q.popleft()
        d = dist[u] + 1
        for v in adj[u]:
            if dist[v] == -1:
                dist[v] = d
                parent[v] = u
                q.append(v)
                
    return dist, parent

def restore_path(start, goal, parent):
    """
    bfs_graph の parent 配列から start -> goal の頂点リストを復元する
    到達不可の場合は空リスト [] を返す
    """
    if start == goal:
        return [start]
    if parent[goal] == -1:
        return []
        
    path = []
    cur = goal
    while cur != -1:
        path.append(cur)
        if cur == start:
            break
        cur = parent[cur]
        
    path.reverse()
    return path
