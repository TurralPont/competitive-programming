#include <iostream>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

#define int long long

const int MAX_NM = 1e5+67;

vector<int> rows[MAX_NM], cols[MAX_NM];

bool solveStart(int x, int y, int d, int N, int M, int K){
    int top=-1, bot=N, left=-1, right=M;
    int px=-1, py=-1;
    int total=1;
    while (px != x || py != y){ // same pos
        px = x; py = y;

        if (d == 0){
            if (rows[x].empty() || rows[x].back() < y){
                y = right-1;
            } else {
                y = min((*lower_bound(rows[x].begin(), rows[x].end(), y)) - 1, right-1);
            }
            top = x;
            d=1;
        } else if (d == 1){
            if (cols[y].empty() || cols[y].back() < x){
                x = bot-1;
            } else {
                x = min((*lower_bound(cols[y].begin(), cols[y].end(), x)) - 1, bot-1);
            }
            right = y;
            d=2;
        } else if (d == 2){
            if (rows[x].empty() || y < rows[x].front()){
                y = left+1;
            } else {
                y = max((*prev(lower_bound(rows[x].begin(), rows[x].end(), y), 1)) + 1, left+1);
            }
            bot = x;
            d=3;
        } else if (d == 3){
            if (cols[y].empty() || x < cols[y].front()){
                x = top+1;
            } else {
                x = max((*prev(lower_bound(cols[y].begin(), cols[y].end(), x), 1)) + 1, top+1);
            }
            left = y;
            d=0;
        }

        total += abs(px-x) + abs(py-y);
    }

    bool res = (N*M - K == total);
    return res;
}

void solve(){
    int N, M, K; cin >> N >> M >> K;

    for (int i=0; i<K; ++i){
        int x, y; cin >> x >> y;
        --x; --y;

        rows[x].push_back(y);
        cols[y].push_back(x);
    }

    for (int i=0; i<MAX_NM; ++i){
        if (!rows[i].empty()) sort(rows[i].begin(), rows[i].end());
        if (!cols[i].empty()) sort(cols[i].begin(), cols[i].end());
    }

    bool res = solveStart(0,0, 0, N, M, K) || solveStart(0,0, 1, N, M, K);
    cout << (res ? "YES\n" : "NO\n");
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}