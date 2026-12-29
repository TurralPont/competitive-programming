#include <iostream>
#include <iomanip>
#include <vector>

using namespace std;

void printHour(int seconds){
  cout << setfill('0') << setw(2) << seconds / 3600 << ":" 
       << setw(2) << (seconds % 3600) / 60 << ":" 
       << setw(2) << (seconds % 60) << '\n';
}

bool solve(){
  int N, Q; cin >> N >> Q;
  if (!cin) return false;

  vector<int> horas;
  for (int i=0; i<N; ++i){
    int h, m, s; char aux;
    cin >> h >> aux >> m >> aux >> s;
    s += 60 * (h*60 + m);
    horas.push_back(s);
  }

  for (int i=0; i<Q; ++i){
    int h, m, s; char aux;
    cin >> h >> aux >> m >> aux >>  s;
    s += 60 * (h*60 + m);

    vector<int>::iterator sig = lower_bound(horas.begin(), horas.end(), s);

    if (sig == horas.end()){
      cout << "NO\n";
    } else {
      printHour(*sig);
    }
  }

  cout << "---\n";
  return true;
}

int main(){
  while(solve());
  return 0;
}