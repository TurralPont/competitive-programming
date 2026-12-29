#include <iostream>
#include <vector>
#include <queue>

using namespace std;

void solve(){
    int N, M; cin >> N >> M;

    priority_queue<int> pqA, pqB;
    for (int i=0; i<N; ++i){
        int x; cin >> x;
        pqA.push(x);
    }
    for (int i=0; i<M; ++i){
        int x; cin >> x;
        pqB.push(x);
    }

    while (!pqA.empty() && !pqB.empty()){
        int a = pqA.top(), b = pqB.top();
        pqA.pop(); pqB.pop();

        int nb = max(0, b-a);
        if (nb) pqB.push(nb);

        if (pqB.empty()){
            cout << "Alice\n";
            return;
        }

        int na = max(0, a - pqB.top());
        if (na) pqA.push(na);

        if (pqA.empty()){
            cout << "Bob\n";
            return;
        }
    }

    if (pqB.empty()){
        cout << "Alice\n";
    } else {
        cout << "Bob\n";
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int T; cin >> T;
    while(T--) solve();
    return 0;
}