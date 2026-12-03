int numDigs(int n)
{
    int cnt = 0;
    while(n)
    {
        n /= 10;
        cnt++;
    }
    return cnt;
}

int getSum(int l, int r, int d, v(int) & p)
{
    int lv = l == 0 ? 0 : p[l - 1][d];
    int rv = p[r][d];
    return rv - lv;
}

void f(v(v(int)) queries, v(int) ar)
{
    int n = ar.size();
    v(v(int)) pref = v(v(int))(n, v(int)(10));
    for (int i = 0; i < n; i++)
    {
        int d = numDigs(ar[i]);
        for (int j = d; j >= 0; j--)
        {
            pref[i][j] = 1;
        }
        if (i)
        {
            for (int j = 0; j < 10; j++)
            {
                pref[i][j] += pref[i - 1][j];
            }
        }
    }
    for (v(int) query : queries)
    {
        int l = query[0], r = query[1], d = query[0];
        cout << getSum(l, r, d, pref) << endl;
    }
}