#include <iostream>
#include <fstream>
#include "alg_graphs.h"

using namespace std;

int main()
{
  vector<vector<int>> test_mat = {
    {0, 10, 15, 20},
    {10, 0, 35, 25},
    {15, 35, 0, 30},
    {20, 25, 30, 0}
  };

  Graph g(test_mat);

  cout << g;

  return 0;
}
