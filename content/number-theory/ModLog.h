/**
 * Author: Bjorn Martinsson
 * Date: 2020-06-03
 * License: CC0
 * Source: own work
 * enDescription: Returns the smallest $x > 0$ s.t. $a^x = b \pmod m$, or
 * $-1$ if no such $x$ exists. modLog(a,1,m) can be used to
 * calculate the order of $a$.
 * Description: 返回最小的 $x > 0$，使得 $a^x = b \pmod m$，
 * 如果不存在这样的 $x$，则返回 $-1$。modLog(a,1,m) 可用于计算 $a$ 的阶。
 * Time: $O(\sqrt m)$
 * Status: tested for all 0 <= a,x < 500 and 0 < m < 500.
 *
 * Details: This algorithm uses the baby-step giant-step method to
 * find (i,j) such that a^(n * i) = b * a^j (mod m), where n > sqrt(m)
 * and 0 < i, j <= n. If a and m are coprime then a^j has a modular
 * inverse, which means that a^(i * n - j) = b (mod m$).
 *
 * However this particular implementation of baby-step giant-step works even
 * without assuming a and m are coprime, using the following idea:
 *
 * Assume p^x is a prime divisor of m. Then we have 3 cases
 *	 1. b is divisible by p^x
 *	 2. b is divisible only by some p^y, 0<y<x
 *	 3. b is not divisible by p
 * The important thing to note is that in case 2, modLog(a,b,m) (if
 * it exists) cannot be > sqrt(m), (technically it cannot be >= log2(m)).
 * So once all exponenents of a that are <= sqrt(m) has been checked, you
 * cannot have case 2. Case 2 is the only tricky case.
 *
 * So the modification allowing for non-coprime input involves checking all
 * exponents of a that are <= n, and then handling the non-tricky cases by
 * a simple gcd(a^n,m) == gcd(b,m) check.
 * 
 * 细节：该算法采用 baby-step giant-step 方法，寻找满足
 * $$a^{n * i}=b * a^j \pmod m$$
 * 的 $$(i,j)$$，其中 $$n>\sqrt m$$ 且 $$0<i,j\le n$$。若 $$a$$ 与 $$m$$ 互质，
 * 则 $$a^j$$ 有模逆元，从而有
 * $$a^{i n-j}=b\pmod m$$。
 * 
 * 不过，这个 BSGS 实现即使不假设 $$a$$ 与 $$m$$ 互质也能工作，思路如下：
 * 
 * 设 $$p^x$$ 是 $$m$$ 的一个素因子幂，则有三种情况：
 * 1. $$b$$ 被 $$p^x$$ 整除；
 * 2. $$b$$ 仅被某个 $$p^y$$ 整除，其中 $$0<y<x$$；
 * 3. $$b$$ 不被 $$p$$ 整除。
 * 
 * 关键是：在情况 2 中，若 `modLog(a,b,m)` 有解，它不可能大于
 * $$\sqrt m$$（严格说不可能大于等于 $$\log_2 m$$）。因此，一旦检查完
 * $$a$$ 的所有不超过 $$\sqrt m$$ 的指数，情况 2 就不可能再发生；而情况 2
 * 是唯一棘手的情况。
 * 
 * 因此，为支持非互质输入，修改方式是先检查所有不超过 $$n$$ 的指数；然后对于
 * 不棘手的情况，通过简单判断$$\gcd(a^n,m)=\gcd(b,m)$$来处理。
 */
#pragma once

ll modLog(ll a, ll b, ll m) {
	ll n = (ll) sqrt(m) + 1, e = 1, f = 1, j = 1;
	unordered_map<ll, ll> A;
	while (j <= n && (e = f = e * a % m) != b % m)
		A[e * b % m] = j++;
	if (e == b % m) return j;
	if (__gcd(m, e) == __gcd(m, b)) 
		rep(i,2,n+2) if (A.count(e = e * f % m))
			return n * i - A[e];
	return -1;
}
