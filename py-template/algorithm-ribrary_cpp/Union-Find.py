#URL:https://github.com/kanztume/template-kyopuro
class UnionFind:
    """
    Union-Find（素集合データ構造）
    経路圧縮 ＋ サイズによるマージでほぼ O(1) で動作
    """
    def __init__(self, n):
        self.n = n
        # 負の値は「根（リーダー）」を表し、その絶対値がグループの要素数
        # 正・0の値は「親の頂点番号」を表す
        self.parent = [-1] * n
        self.group_count = n

    def find(self, x):
        """x が属するグループの根（リーダー）を返す"""
        if self.parent[x] < 0:
            return x
        # 経路圧縮（次から一発で根にたどり着けるように繋ぎ直す）
        self.parent[x] = self.find(self.parent[x])
        return self.parent[x]

    def union(self, x, y):
        """x と y のグループを合体させる（すでに同じなら False を返す）"""
        x = self.find(x)
        y = self.find(y)
        if x == y:
            return False

        # サイズが大きい方（値がより小さい負の数）に小さい方をくっつける
        if self.parent[x] > self.parent[y]:
            x, y = y, x

        self.parent[x] += self.parent[y]
        self.parent[y] = x
        self.group_count -= 1
        return True

    def same(self, x, y):
        """x と y が同じグループに属しているか判定"""
        return self.find(x) == self.find(y)

    def size(self, x):
        """x が属するグループの要素数を返す"""
        return -self.parent[self.find(x)]

    def groups(self):
        """現在の全グループをリストのリストで返す（デバッグやスコア計算用）"""
        res = {}
        for i in range(self.n):
            root = self.find(i)
            if root not in res:
                res[root] = []
            res[root].append(i)
        return list(res.values())
