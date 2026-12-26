/* 汎用ビームサーチ（Beam Search）ライブラリ
URL: https://github.com/kanztume/template-kyopuro

- State       : 状態の型（score, 盤面, 履歴 ans などを持たせる）
- init_state  : 初期状態（turn = 0 の状態）
- max_turn    : 最大ターン数（例: イントロコンなら D）
- beam_width  : ビーム幅（残す候補の数）
- expand_func : (const State& cur, int turn) -> vector<State>
                cur から 1ターン進めた「次の候補すべて」を返す関数
- maximize    : true=最大化問題, false=最小化問題
<使い方>
// ① 問題に合わせて「状態」を定義する
struct State {
    ll score = 0;        // 評価スコア（必須：ライブラリ内で .score を参照する）
    vector<int> ans;     // これまでの行動履歴
    // ここに「今の位置」「last配列」「訪問済みフラグ」などを自由に追加する
};

void solve() {
    // [A] 入力受け取り
    // ...

    // [B] 初期状態を作る
    State init_state;
    init_state.score = 0;
    // init_state.last.assign(26, 0); など

    // [C] 1ターン進める処理（expand）を書く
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

    // [D] ビームサーチを実行
    int MAX_TURN = D;        // ターン数
    int BEAM_WIDTH = 50;     // ビーム幅（まず 1 → 10 → 50 と変えて試すと面白い）
    State best = beam_search(init_state, MAX_TURN, BEAM_WIDTH, expand, true);

    // [E] 答えの出力
    for (int a : best.ans) {
        cout << a << "\n";
    }
}
*/
template <typename State, typename ExpandFunc>
State beam_search(
    const State& init_state,
    int max_turn,
    int beam_width,
    ExpandFunc expand_func,
    bool maximize = true
) {
    // 今のターンの候補
    vector<State> beam = {init_state};

    // スコアの比較ルール（大きい順 or 小さい順）
    auto comp = [&](const State& a, const State& b) {
        return maximize ? (a.score > b.score) : (a.score < b.score);
    };

    for (int turn = 0; turn < max_turn; turn++) {
        vector<State> next_beam;

        for (const auto& cur : beam) {
            // cur から行ける次の手をすべて展開して追加
            auto children = expand_func(cur, turn);
            for (auto& nxt : children) {
                next_beam.push_back(std::move(nxt));
            }
        }

        if (next_beam.empty()) break;

        // 上位 beam_width 個だけ残す（全部ソートするより nth_element の方が高速）
        if ((int)next_beam.size() > beam_width) {
            nth_element(
                next_beam.begin(),
                next_beam.begin() + beam_width,
                next_beam.end(),
                comp
            );
            next_beam.resize(beam_width);
        }

        // 上位 beam_width 個をスコア順に並べて次のターンへ
        sort(next_beam.begin(), next_beam.end(), comp);
        beam = std::move(next_beam);

        // 制限時間が近づいたら打ち切り（任意）
        if (is_time_up()) break;
    }

    // 最後に一番良かった状態を返す
    return beam[0];
}
