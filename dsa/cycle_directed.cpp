class Solution {
    bool check(vector<vector<int>> &g, vector<int> &f, int x) {
        f[x] = 1;
        bool ans = true;
        for(int i : g[x]) {
            if(f[i] == 1) return false;
            if(f[i] == 0) ans = ans && check(g,f,i);
        }
        f[x] = 2;
        return ans;
    }
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        int n = numCourses;
        vector<vector<int>> g(n);
        for(auto p : prerequisites) g[p[1]].push_back(p[0]);
        vector<int> f(n,0);
        bool ans = true;
        for(int i = 0; i < n; i++) {
            if(f[i] == 0) ans = ans && check(g,f,i);
        }
        return ans;
    }
};