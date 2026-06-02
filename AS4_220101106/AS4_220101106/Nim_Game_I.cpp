#include <bits/stdc++.h>
using namespace std;
#define ll long long
/*#define MAXN 10000001
int spf[MAXN];
void sieve()
{
    spf[1] = 1;
    for (int i = 2; i < MAXN; i++)
        spf[i] = i;
    for (int i = 4; i < MAXN; i += 2)
        spf[i] = 2;
    for (int i = 3; i * i < MAXN; i++)
    {
        if (spf[i] == i)
        {
            for (int j = i * i; j < MAXN; j += i)
                if (spf[j] == j)
                    spf[j] = i;
        }
    }
}
vector<int> getFactorization(int x)
{
    vector<int> ret;
    while (x != 1)
    {
        ret.push_back(spf[x]);
        x = x / spf[x];
    }
    return ret;
}
*/
int main()
{
    // sieve();
    // vector<int> p = getFactorization(x);
    /*Binary search*/
    /*int lo = 0;
    int hi = n;
    int ans = lo;
    while (lo <= hi)
    {
        int mid = (lo + hi) / 2;
        if (check(mid, a, n))
        {
            ans = mid;
            lo = mid + 1;
        }
        else
        {
            hi = mid - 1;
        }
    }
    cout << ans << endl;*/
    return 0;
}