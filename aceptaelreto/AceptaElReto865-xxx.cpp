#include <iostream>
#include <vector>
#include <string>

using namespace std;

const int modI[4] = {-1, 0, +1, 0};
const int modJ[4] = {0, +1, 0, -1};

bool dfs(int i, int j, int pi, int pj, vector<vector<int>> & state, vector<string> & Grid, int N, int M){
    if (state[i][j] == -1) return false;
    else if (state[i][j] == 1) return true;
    state[i][j] = -1; 

    for (int k=0; k<4; ++k){
        int ni = i+modI[k], nj = j+modJ[k];

        if (ni<0 || ni>=N || nj<0 || nj>=M-1) continue;
        if (ni == pi && nj == pj) continue;
        if (Grid[ni][nj] == '.') continue;

        bool res = dfs(ni, nj, i, j, state, Grid, N, M);
        if (!res) return false;
    }

    state[i][j] = 1;
    return true;
}

bool solve(){ // cycles (w/o Mth column)
    int N, M; cin >> N >> M;
    if (N == 0) return false;
    swap(N,M);

    vector<string> Grid(N);
    for (string & s : Grid) cin >> s;

    if (M == 1){
        cout << "SEGURO\n";
        return true;
    }

    vector<vector<int> > state(N, vector<int>(M-1, 0));
    bool res = dfs(0,0, -1,-1, state, Grid, N, M);
    
    cout << (res ? "SEGURO\n" : "NO SEGURO\n");

    return true;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    while (solve());
    return 0;
}