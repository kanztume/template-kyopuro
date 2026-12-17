#URL:https://github.com/kanztume/template-kyopuro
import sys
import time
import random
import math

# 1. 高速入力・入力受け取りヘルパー
input = sys.stdin.readline

def ii():
    """1つの整数を受け取る（例: N = ii()）"""
    return int(input())

def il():
    """1行の複数の整数をリストで受け取る（例: H, W = il()）"""
    return list(map(int, input().split()))

def ig_str(H):
    """H行の文字列グリッドを受け取る（例: grid = ig_str(H)）"""
    return [list(input().strip()) for _ in range(H)]

def ig_int(H):
    """H行のスペース区切り整数グリッドを受け取る（例: grid = ig_int(H)）"""
    return [list(map(int, input().split())) for _ in range(H)]

def debug(*args):
    """採点に影響しないデバッグ出力"""
    print(*args, file=sys.stderr)

# 2. 時間管理
START_TIME = time.perf_counter()
TIME_LIMIT = 1.85

def elapsed():
    """開始からの経過時間（秒）"""
    return time.perf_counter() - START_TIME

def is_time_up():
    """制限時間を超えたか判定"""
    return elapsed() > TIME_LIMIT

# 3. 二次元配列・盤面・距離の便利関数
DIRS = [(-1, 0, 'U'), (1, 0, 'D'), (0, -1, 'L'), (0, 1, 'R')]

def make_grid(H, W, val=0):
    """H×W の二次元配列を初期値 val で作成する"""
    return [[val] * W for _ in range(H)]

def copy_grid(grid):
    """二次元配列を高速にコピーする"""
    return [row[:] for row in grid]

def in_bounds(r, c, H, W):
    """(r, c) が H×W の盤面内か判定"""
    return 0 <= r < H and 0 <= c < W

def manhattan(r1, c1, r2, c2):
    """2点間のマンハッタン距離"""
    return abs(r1 - r2) + abs(c1 - c2)

# 4. メイン処理
def solve():
    # [A] 入力の受け取り例
    # H, W = il()
    # grid = ig_str(H)
    # visited = make_grid(H, W, False)
    
    # [B] 初期解（貪欲法など）
    best_ans = None
    best_score = -10**18
    
    # [C] 山登り法
    loops = 0
    while not is_time_up():
        loops += 1
        
        # 1. 今の答えを少し変えてみる
        # new_ans = ...
        # new_score = ...
        
        # 2. スコアが良くなったら採用
        # if new_score > best_score:
        #     best_score = new_score
        #     best_ans = new_ans
        break  # 山登りの中身を書いたら消す
        
    debug(f"ループ回数: {loops}, 経過時間: {elapsed():.2f}s, スコア: {best_score}")
    
    # [D] 答えの出力
    # print(best_ans)

if __name__ == "__main__":
    solve()
