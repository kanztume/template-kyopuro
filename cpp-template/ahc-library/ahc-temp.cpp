// URL: https://github.com/kanztume/template-kyopuro
#include <bits/stdc++.h>
using namespace std;

// 0. 型エイリアス・マクロ
using ll = long long;
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()

// 1. デバッグ出力（採点に影響しない標準エラー出力）
template <typename... Args>
void debug(Args&&... args) {
    ((cerr << args << " "), ...);
    cerr << "\n";
}

// 2. 時間管理
const auto START_TIME = chrono::steady_clock::now();
double TIME_LIMIT = 1.85; // 制限時間に合わせて変更（例: 2.0s -> 1.85, 5.0s -> 4.80）

double elapsed() {
    auto now = chrono::steady_clock::now();
    return chrono::duration<double>(now - START_TIME).count();
}

bool is_time_up() {
    return elapsed() > TIME_LIMIT;
}

// 乱数生成器（シード固定）
mt19937 rng(42);

// 3. 二次元配列・盤面・距離の便利関数
const vector<tuple<int, int, char>> DIRS = {
    {-1, 0, 'U'}, {1, 0, 'D'}, {0, -1, 'L'}, {0, 1, 'R'}
};

//二次元配列ショートカット
//auto [変数名] = make_vec2<型>([縦], [横], [初期値]);
template <typename T>
inline vector<vector<T>> make_vec2(const size_t H, const size_t W, const T& init) {
    return vector<vector<T>>(H, vector<T>(W, init));
}
template <typename T>
inline vector<vector<T>> make_vec2(const size_t H, const size_t W) {
    return vector<vector<T>>(H, vector<T>(W));
}

bool in_bounds(int r, int c, int H, int W) {
    return 0 <= r && r < H && 0 <= c && c < W;
}

int manhattan(int r1, int c1, int r2, int c2) {
    return abs(r1 - r2) + abs(c1 - c2);
}

// 4. メイン処理
void solve() {
    // [A] 入力の受け取り例
    // int H, W;
    // cin >> H >> W;
    // vector<string> grid(H);
    // for (int i = 0; i < H; i++) cin >> grid[i];
    // auto visited = make_vec2<bool>(H, W, false);

    // [B] 初期解（貪欲法など）
    ll best_score = -1e18;
    // ここに初期解の変数（例: vector<int> best_ans;）を定義

    // [C] 山登り法
    ll loops = 0;
    while (!is_time_up()) {
        loops++;

        // 1. 今の答えを少し変えてみる
        // int idx = rng() % N;
        // auto new_ans = best_ans;
        // ll new_score = ...;

        // 2. スコアが良くなったら採用
        // if (new_score > best_score) {
        //     best_score = new_score;
        //     best_ans = new_ans;
        // }
        break; // 山登りの中身を書いたら消す
    }

    cerr << fixed << setprecision(2);
    debug("ループ回数:", loops, "経過時間:", elapsed(), "s, スコア:", best_score);

    // [D] 答えの出力
    // cout << ... << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}
