#include <iostream>
#include <vector>
#include <utility>

using namespace std;

vector<int > pigeonHole(vector<int> numbers)
{
  int max = 0, min = 0;
  for (int i = 0; i < numbers.size(); i++)
  {
    if (numbers[i] > max)
    {
      max = numbers[i];
    }
  }
  for (int i = 0; i < numbers.size(); i++)
  {
    if (numbers[i] < min)
    {
      min = numbers[i];
    }
  }
  int range = max - min + 1;
  vector<pair<int, int> > holes(range, make_pair(0, 0));
  for (int i = 0; i < numbers.size(); i++)
  {
    holes[numbers[i] - min].first = numbers[i];
    holes[numbers[i] - min].second++;
  }
  vector<int> sortedList;
  for (int i = 0; i < holes.size(); i++)
  {
    while(holes[i].second--){
      sortedList.push_back(holes[i].first);
    }
  }
  return sortedList;
}
int main()
{
  int length;
  cin >> length;
  vector<int> numbers(length);
  for (int i = 0; i < length; i++)
  {
    cin >> numbers[i];
  }
  vector<int> sortedList = pigeonHole(numbers);
  cout << "Sorted list: \n";
  for (int i = 0; i < sortedList.size(); i++)
  {
    cout << sortedList[i] << " ";
  }
  cout << "\n";
}

