#include <iostream>
#include <vector>

using namespace std;

void solve(){
    int N, M, T; cin >> N >> M >> T;

    vector<int> a(N);
    for (int i=0; i<N; ++i){
        int hh,mm,ss;
        char aux;

        cin >> hh >> aux >> mm >> aux >> ss;

        a[i] = 3600*hh + 60*mm + ss;
    }

    int l=0, users=0, mx=0, res=0;

    vector<int> id(N);
    for (int r=0; r<N; ++r){
        while (l < r && a[r]-a[l]+1 > T){
            if (l+1 < N && id[l] != id[l+1]){
                --users;
            }
            ++l;
        }

        if (users == M){
            id[r] = id[r-1];
        } else {
            id[r] = ++res;
            ++users;
        }

        mx = max(mx, users);
    }

    if (mx < M){
        cout << "No solution\n";
        return;
    }
    
    cout << res << '\n';
    for (int n : id){
        cout << n << '\n';
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    solve();
    return 0;
}