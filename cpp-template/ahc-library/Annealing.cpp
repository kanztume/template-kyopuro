// 汎用焼きなまし法（Simulated Annealing）ライブラリ
// - State        : 解の型（vector<ll>, string, 独自struct など何でもOK）
// - init_state   : 初期解
// - init_score   : 初期解のスコア
// - eval_func    : State -> ll（スコアを返す関数）
// - neighbor_func: const State& -> State（少し変えた次の解を返す関数）
// - start_temp   : 開始温度（スコアの1回の変動幅くらいが目安）
// - end_temp     : 終了温度（0より少し大きい値）
// - maximize     : true=最大化問題, false=最小化問題
//
// 【呼び出し方・使用例】
// // 1. スコア計算関数（ラムダ式）
// auto eval = [&](const vector<ll>& ans) {
//     return P_total(D, ans, S, C);
// };
//
// // 2. 近傍生成関数（1点変更 or 2点スワップの例）
// auto neighbor = [&](const vector<ll>& ans) {
//     vector<ll> nxt = ans;
//     if (rng() % 2 == 0) {
//         nxt[rng() % D] = rng() % 26;
//     } else {
//         swap(nxt[rng() % D], nxt[rng() % D]);
//     }
//     return nxt;
// };
//
// // 3. 実行（最大化なら maximize = true, 最小化なら false）
// auto [best_score, best_ans] = simulated_annealing(
//     answer, init_score, eval, neighbor, 2000.0, 10.0, true
// );
template <typename State, typename EvalFunc, typename NeighborFunc>
pair<ll, State> simulated_annealing(
    State init_state,
    ll init_score,
    EvalFunc eval_func,
    NeighborFunc neighbor_func,
    double start_temp = 2000.0,
    double end_temp = 10.0,
    bool maximize = true
) {
    State cur_state = init_state;
    ll cur_score = init_score;

    State best_state = cur_state;
    ll best_score = cur_score;

    ll loops = 0;
    while (!is_time_up()) {
        loops++;

        double progress = elapsed() / TIME_LIMIT;
        double temp = start_temp + (end_temp - start_temp) * progress;

        State next_state = neighbor_func(cur_state);
        ll next_score = eval_func(next_state);

        // 最大化なら (next - cur)、最小化なら (cur - next)
        double diff = maximize ? (double)(next_score - cur_score)
                               : (double)(cur_score - next_score);

        double prob = (diff >= 0.0) ? 1.0 : exp(diff / temp);
        double r = (double)rng() / rng.max();

        if (prob > r) {
            cur_score = next_score;
            cur_state = std::move(next_state);

            bool is_best = maximize ? (cur_score > best_score) : (cur_score < best_score);
            if (is_best) {
                best_score = cur_score;
                best_state = cur_state;
            }
        }
    }

    cerr << fixed << setprecision(2);
    debug("SA ループ回数:", loops, "経過時間:", elapsed(), "s, スコア:", best_score);

    return {best_score, best_state};
}
