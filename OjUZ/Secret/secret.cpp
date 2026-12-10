#include "secret.h"
#include <vector>

using namespace std;

static const int MAXN = 1000 + 5;

int n, q;
vector<long long> x, ans;

long long dat[9][MAXN];
int mask[MAXN];

void divi(int l, int r, int lev) {  // generate dat and mask
	if (l == r) return;
	if (l == r - 1) return;

	int m = (l + r) / 2;

	dat[lev][m] = x[m];
	for (int i = m - 1; i >= l; i--) dat[lev][i] = Secret(x[i], dat[lev][i + 1]);

	dat[lev][m + 1] = x[m + 1];
	for (int i = m + 2; i <= r; i++) dat[lev][i] = Secret(dat[lev][i - 1], x[i]);

	for (int i = m + 1; i <= r; i++) mask[i] ^= (1 << lev);

	divi(l, m, lev + 1);
	divi(m + 1, r, lev + 1);
}

void Init(int N, int A[])
{
  for (size_t i = 0; i < N; i++)
  {
    x.push_back(A[i]);
  }

  divi(0, N - 1, 0);
}

int Query(int L, int R)
{
  int ret = 0;

  if (L == R)
  {
    ret = x[L];
  }
  else if (L == R - 1)
  {
    ret = Secret(x[L], x[R]);
  }
  else
  {
    int lev = __builtin_ctz(mask[R] ^ mask[L]);
    ret = Secret(dat[lev][L], dat[lev][R]);
  }

  return ret;
}
