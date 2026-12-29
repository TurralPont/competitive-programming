#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

void solve(){
    int N, X, Y; cin >> N >> X >> Y;

    vector<int> a(X);
    for (int & x : a) cin >> x;
    sort(a.begin(), a.end());
    a.push_back(N + a[0]); 

    int res = X+Y - 2; // inner polygon

    vector<int> oddGaps, evenGaps;
    for (int i=0; i<X; ++i){
        int g = a[i+1] - a[i] - 1;

        if (g == 0){
            continue;
        } else if (g == 1){
            ++res;
        } else if (g % 2 != 0){
            oddGaps.push_back(g);
        } else {
            evenGaps.push_back(g);
        }
    }
    sort(oddGaps.begin(), oddGaps.end());
    sort(evenGaps.begin(), evenGaps.end());

    for (int g : oddGaps){ // outer triangles
        int cost = g/2;

        if (Y >= cost){
            res += cost+1;
            Y -= cost;
        } else {
            res += Y;
            Y = 0;
            break;
        }
    }
    
    for (int g : evenGaps){
        int cost = g/2;

        if (Y >= cost){
            res += cost;
            Y -= cost;
        } else {
            res += Y;
            Y = 0;
            break;
        }
    }

    res = min(res, N-2);
    cout << res << '\n';
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while (T--) solve();
    return 0;
}