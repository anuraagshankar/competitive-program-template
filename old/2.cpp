#include <iostream>
#include <algorithm>
#include <vector>
#include <set>
using namespace std;

int main() 
{
	set<int> x;
    x.insert(5);
    x.insert(7);
    x.insert(6);
    x.erase(--x.end());
    cout << *(x.rbegin()) << endl;
	return 0;
}
