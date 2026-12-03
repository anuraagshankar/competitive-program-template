#include <iostream>
#include <vector>
#include <set>
#include <unordered_set>
#include <map>
#include <unordered_map>
#include <math.h>
#define fast_io ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
using namespace std;
typedef long long int lli;
typedef set<lli>::iterator si;
typedef set<lli>::reverse_iterator rsi;
typedef unordered_set<lli>::iterator usi;
typedef map<lli,lli>::iterator mi;
typedef map<lli,lli>::reverse_iterator rmi;
typedef unordered_map<lli,lli>::iterator umi;
typedef pair<lli,lli> pll;

lli treeSize(lli n)
{
	lli i = 1;
	while(i < n) i *= 2;
	return 2*i-1;
}

void generateTree(vector<lli> &x, vector<lli> &tree, lli i, lli low, lli high)
{
	if(low >= high)
	{
		tree[i] = x[low];
		return;
	}
	lli mid = (low+high)/2;
	generateTree(x,tree,2*i+1,low,mid);
	generateTree(x,tree,2*i+2,mid+1,high);
	tree[i] = 0;
}

vector<lli> createTree(vector<lli> x)
{
	lli n = treeSize(x.size());
	vector<lli> segTree(n,-1);
	generateTree(x,segTree,0,0,x.size()-1);
	return segTree;
}

void updateTree(vector<lli> &tree, lli delta, lli i, lli low, lli high, lli st, lli en) // low,high = given range; st,en = cur range;
{
	if(st >= low && en <= high) // complete overlap
	{
		tree[i] += delta;
		return;
	}
	if((st<low && en<low) || (st>high && en>high)) // no overlap
	{
		return;
	}

	// partial overlap
	if(tree[i])
	{
		tree[2*i+1] += tree[i];
		tree[2*i+2] += tree[i];
		tree[i] = 0;
	}
	lli mid = (st+en)/2;
	updateTree(tree, delta, 2*i+1, low, high, st, mid);
	updateTree(tree, delta, 2*i+2, low, high, mid+1, en);
}

lli getValue(vector<lli> &tree, lli idx, lli i, lli low, lli high)
{
	if(low == high)
	{
		if(low == idx) return tree[i];
		else return -1;
	}
	if(tree[i])
	{
		tree[2*i+1] += tree[i];
		tree[2*i+2] += tree[i];
		tree[i] = 0;
	}
	lli mid = (low+high)/2;
	if(idx <= mid) return getValue(tree,idx,2*i+1,low,mid);
	else return getValue(tree,idx,2*i+2,mid+1,high);
}

int main() 
{
	vector<lli> x = {1,3,4,12,16};
	vector<lli> tree = createTree(x);
	updateTree(tree,1,0,2,3,0,x.size()-1);
	for(lli i = 0; i < tree.size(); i++) cout << tree[i] << ' ';
	cout << '\n';
	lli a = getValue(tree,2,0,0,x.size()-1);
	cout << a << endl;
	for(lli i = 0; i < tree.size(); i++) cout << tree[i] << ' ';
	cout << '\n';
}
