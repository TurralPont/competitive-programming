#include <iostream>
#include <vector>

using namespace std;

int find (int ix, vector<int> & nxt, vector<int> & res, int N){
    if (ix < 0 || ix >= N) return -1;
    if (res[ix] == -1) return ix;

    return nxt[ix] = find(nxt[ix], nxt, res, N);
}

void solve(){
    int N, K; cin >> N >> K;

    vector<int> a(N);
    for (int & x : a) cin >> x;

    vector<int> pos(N+1);
    for (int i=0; i<N; ++i) pos[a[i]] = i;

    vector<vector<int> > nxt(2, vector<int>(N));
    for (int j=0; j<2; ++j){
        for (int i=0; i<N; ++i){
            nxt[j][i] = i;
        }
    }

    vector<int> res(N,-1);
    int turn=0;
    for (int i=N; i>=1; --i){
        int p=pos[i];
        if (res[p] != -1) continue;

        int team = (turn == 0 ? 1 : 2);
        turn ^= 1;

        vector<int> vec;
        int ext[2];
        for (int j=0; j<2; ++j){
            int ix=p, cnt=0;

            while (cnt <= K && ix >= 0 && ix < N){
                res[ix] = team;
                vec.push_back(ix);
                ++cnt;

                ix += (j == 0 ? +1 : -1);
                ix = find(ix, nxt[j], res, N);
            }

            ext[j] = ix;
        }
        
        for (int x : vec){
            for (int j=0; j<2; ++j){
                nxt[j][x] = ext[j];
            }
        }
    }

    for (int x : res) cout << x;
    cout << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}