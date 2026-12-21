// URL: https://github.com/kanztume/template-kyopuro
#include <bits/stdc++.h>
using namespace std;

/* AHC用 汎用ビームサーチ（時間制限・重複除去・経路復元対応）
 *
 * テンプレート引数:
 *   State: 盤面や座標などをまとめた構造体など
 *   Action: 1ターンの行動を表す型（int, char, pairなど）
 *   Score: スコアの型（通常 long long や double）
 *   GetNext: 状態 state を受け取り、vector<tuple<Score, State, Action>> を返す関数
 *   GetHash: (任意) 状態 state を受け取り、uint64_t などのハッシュ値を返す関数
 *
 * 戻り値:
 *   tuple<Score, State, vector<Action>> (best_score, best_state, best_actions)
 * 使い方:
     // ① 問題に合わせて「状態」を定義する
    struct State {
        ll score = 0;        // 評価スコア（必須：ライブラリ内で .score を参照する）
        vector<int> ans;     // これまでの行動履歴
        // ここに「今の位置」「last配列」「訪問済みフラグ」などを自由に追加する
    };

    // solve関数の中に書く
        // 初期状態を作る
        State init_state;
        init_state.score = 0;
        // init_state.last.assign(26, 0); など
    
        // 1ターン進める処理（expand）を書く
        auto expand = [&](const State& cur, int turn) {
            vector<State> children;
    
            for (int action = 0; action < ACTION_COUNT; action++) {
                State nxt = cur;
                // ここに action を選んだときの
                // 1. スコアの更新 (nxt.score += ...)
                // 2. 状態の更新 (last や位置の更新)
                // 3. 履歴の追加 (nxt.ans.push_back(action))
                // を書く
                children.push_back(std::move(nxt));
            }
    
            return children;
        };
    
        // ビームサーチを実行
        int MAX_TURN = D;        // ターン数
        int BEAM_WIDTH = 50;     // ビーム幅（まず 1 → 10 → 50 と変えて試すと面白い）
        State best = beam_search(init_state, MAX_TURN, BEAM_WIDTH, expand, true);
 */
template <typename State, typename Action, typename Score = long long, typename GetNext, typename GetHash = std::nullptr_t>
tuple<Score, State, vector<Action>> beam_search(
    const State& initial_state,
    int max_turn,
    GetNext get_next_states,
    int beam_width = 50,
    double time_limit = 1.80,
    GetHash get_hash = nullptr
) {
    auto start_time = chrono::steady_clock::now();
    auto elapsed = [&]() {
        auto now = chrono::steady_clock::now();
        return chrono::duration<double>(now - start_time).count();
    };

    struct Node {
        Score score;
        int uid;
        State state;
        vector<Action> actions;
    };

    int uid = 0;
    vector<Node> beam;
    beam.push_back({Score(0), uid, initial_state, {}});

    Node best_overall = beam[0];

    for (int turn = 0; turn < max_turn; turn++) {
        double el = elapsed();
        if (el > time_limit) break;

        // 残り時間が少なくなったら、TLE防止のためにビーム幅を自動で小さくする
        double rem_time = time_limit - el;
        int rem_turns = max_turn - turn;
        int current_width = beam_width;
        if (rem_time < 0.3 && rem_turns > 0) {
            current_width = max(1, min(beam_width, (int)(beam_width * (rem_time / 0.3))));
        }

        vector<Node> next_candidates;
        // 重複除去用のセット（GetHash が指定されている場合のみ使う）
        unordered_set<uint64_t> seen;

        for (const auto& node : beam) {
            for (const auto& [next_score, next_state, action] : get_next_states(node.state)) {
                if constexpr (!is_same_v<GetHash, std::nullptr_t>) {
                    uint64_t h = get_hash(next_state);
                    if (seen.count(h)) continue;
                    seen.insert(h);
                }

                uid++;
                vector<Action> next_actions = node.actions;
                next_actions.push_back(action);
                next_candidates.push_back({next_score, uid, next_state, move(next_actions)});
            }
        }

        // これ以上進める手がない場合は終了
        if (next_candidates.empty()) break;

        // スコアが高い順に上位 current_width 個だけ残す（全体sortより高速）
        auto cmp = [](const Node& a, const Node& b) {
            if (a.score != b.score) return a.score > b.score;
            return a.uid < b.uid;
        };

        if ((int)next_candidates.size() > current_width) {
            nth_element(next_candidates.begin(), next_candidates.begin() + current_width, next_candidates.end(), cmp);
            next_candidates.resize(current_width);
        }
        sort(next_candidates.begin(), next_candidates.end(), cmp);

        beam = move(next_candidates);

        if (beam[0].score > best_overall.score) {
            best_overall = beam[0];
        }
    }

    const Node& final_best = !beam.empty() ? beam[0] : best_overall;
    return {final_best.score, final_best.state, final_best.actions};
}
