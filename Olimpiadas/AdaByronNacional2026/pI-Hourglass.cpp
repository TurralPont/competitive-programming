#include <iostream>
#include <vector>
#include <string>
#include <cmath>

using namespace std;

char norm(char c){
    return (c == '#' ? ' ' : c);
}

char inv(char c){
    return (c == '#' ? '*' : (c == '*' ? ' ' : c));
}

void print(vector<string> & Glass, int N, int L){
    for (int i=0; i<L; ++i){
        for (int j=0; j<N; ++j){
            cout << norm(Glass[i][j]);
        }
        cout << '\n';   
    }

    for (int i=L-1; i>=0; --i){
        for (int j=N-1; j>=0; --j){
            cout << inv(Glass[i][j]);
        }
        cout << '\n';   
    }
}

void solve(){
    int L, T; cin >> L >> T;

    int N=2*L-1 + 2;
    int mid = N/2;
    vector<string> Glass(L, string(N, ' '));
    for (int i=0; i<L; ++i){
        Glass[i][i] = '\\';
        for (int j=i+1; j<N-i-1; ++j){
            Glass[i][j] = '*';
        }
        Glass[i][N-1-i] = '/';
    }   

    int S = sqrt(T);
    int M = 2*S-1;
    for (int i=0; i<S; ++i){
        for (int j=0; j<=(M-1-2*i)/2; ++j){
            Glass[i][mid+j] = Glass[i][mid-j] = '#';
        }
    }

    int Q=T - S*S;
    for (int i=0; Q>0 && i<S; ++i){
        int mMid = (M-1-2*i)/2;
        Glass[i][mid + mMid+1] = '#';
        --Q;
    }
    for (int i=0; Q>0 && i<S; ++i){
        int mMid = (M-1-2*i)/2;
        Glass[i][mid - mMid-1] = '#';
        --Q;
    }

    print(Glass, N, L);
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}