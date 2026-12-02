#include <iostream>
#include <fstream>
#include "alg_graphs.h"

using namespace std;

int main()
{
  Graph g(4);

  g.add_edge(0,1,5);
  g.add_edge(1,2,10);
  g.add_edge(2,3,15);
  g.add_edge(3,0,20);

  cout << g;

  return 0;
}
