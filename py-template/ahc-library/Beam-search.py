#URL:https://github.com/kanztume/template-kyopuro
import time
import heapq

def beam_search(initial_state, max_turn, get_next_states, beam_width=50, time_limit=1.80, get_hash=None):
    """
    AHC用 汎用ビームサーチ（時間制限・重複除去・経路復元対応）
    
    引数:
      initial_state: 初期状態（盤面や座標などをまとめたオブジェクト・タプル・辞書など）
      max_turn: 最大ターン数（ステップ数）
      get_next_states: 状態 state を受け取り、[(次状態のスコア, 次のstate, 選択した行動), ...] のリストを返す関数
      beam_width: 各ターンで生き残らせる最大候補数（ビーム幅 K）
      time_limit: 制限時間（秒）。時間が迫ると自動でビーム幅を縮めてTLEを防ぐ
      get_hash: (任意) 重複除去用のハッシュ値を返す関数。同じ盤面を複数残したくないときに指定する
      
    戻り値:
      (best_score, best_state, best_actions)
        best_score: 最終的に1位だったルートのスコア
        best_state: 最終的に1位だった状態
        best_actions: 1位になるまでに選んだ行動のリスト [act1, act2, ...]
    """
    start_time = time.perf_counter()
    
    # 各候補を (score, tie_breaker, state, actions) で保持
    # tie_breaker はスコアが同点のときに state 同士を比較してエラーになるのを防ぐ連番
    uid = 0
    beam = [(0, uid, initial_state, [])]
    
    best_overall = beam[0]

    for turn in range(max_turn):
        elapsed = time.perf_counter() - start_time
        if elapsed > time_limit:
            break
            
        # 残り時間が少なくなったら、TLE防止のためにビーム幅を自動で小さくする
        rem_time = time_limit - elapsed
        rem_turns = max_turn - turn
        current_width = beam_width
        if rem_time < 0.3 and rem_turns > 0:
            current_width = max(1, min(beam_width, int(beam_width * (rem_time / 0.3))))

        next_candidates = []
        seen = set() if get_hash is not None else None

        for score, _, state, actions in beam:
            for next_score, next_state, action in get_next_states(state):
                # 重複除去（同じ盤面がすでに候補にある場合はスキップ）
                if seen is not None:
                    h = get_hash(next_state)
                    if h in seen:
                        continue
                    seen.add(h)
                    
                uid += 1
                next_candidates.append((next_score, uid, next_state, actions + [action]))

        # これ以上進める手がない場合は終了
        if not next_candidates:
            break

        # スコアが高い順に上位 current_width 個だけ残す
        # heapq.nlargest を使うと全体を sort するより速い
        beam = heapq.nlargest(current_width, next_candidates, key=lambda x: x[0])
        
        if beam[0][0] > best_overall[0]:
            best_overall = beam[0]

    # 最後のターンまで生き残った中の1位（または途中経過の最高スコア）を返す
    final_best = beam[0] if beam else best_overall
    return final_best[0], final_best[2], final_best[3]
