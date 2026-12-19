/**
 * Author: Tuan Nguyen (mtuann), adapted by Codex
 * Date: 2026-12-18
 * License: MIT, Copyright (c) 2026 Tuan Nguyen (mtuann)
 * Source: https://github.com/mtuann/competitive-programming-cpp/blob/main/templates/foundations/median-of-medians.cpp
 * enDescription: Partitions $[lo,hi)$ in place like
 *   \texttt{nth\_element} and returns $a[k]$. By default,
 *   $hi=-1$ means $hi=|a|$. The zero-based absolute index
 *   $k$ must satisfy $0 \le lo \le k < hi \le |a|$.
 * Description: 像 \texttt{nth\_element} 一样原地划分区间
 *   $[lo,hi)$ 并返回 $a[k]$。默认值 $hi=-1$ 表示 $hi=|a|$。
 *   $k$ 为从 $0$ 开始的绝对下标，满足 $0 \le lo \le k < hi \le |a|$。
 * Time: 最坏 $O(hi-lo)$
 * Status: stress-tested
 */
#pragma once

template<class T>
T bfprt(vector<T>& a, int k, int lo = 0, int hi = -1) {
	if (hi < 0) hi = sz(a);
	while (hi - lo > 5) {
		int g = 0;
		for (int s = lo; s < hi; s += 5) {
			int e = min(s + 5, hi);
			sort(a.begin() + s, a.begin() + e);
			swap(a[lo + g], a[s + (e - s - 1) / 2]);
			++g;
		}
		T p = bfprt(a, lo + (g - 1) / 2, lo, lo + g);
		int lt = lo, i = lo, gt = hi;
		while (i < gt) {
			if (a[i] < p) swap(a[lt++], a[i++]);
			else if (p < a[i]) swap(a[i], a[--gt]);
			else ++i;
		}
		if (k < lt) hi = lt;
		else if (k >= gt) lo = gt;
		else return a[k];
	}
	sort(a.begin() + lo, a.begin() + hi);
	return a[k];
}

/// Permission is hereby granted, free of charge, to any person obtaining a copy
/// of this software and associated documentation files (the "Software"), to deal
/// in the Software without restriction, including without limitation the rights
/// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
/// copies of the Software, and to permit persons to whom the Software is
/// furnished to do so, subject to the following conditions:
///
/// The above copyright notice and this permission notice shall be included in all
/// copies or substantial portions of the Software.
///
/// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
/// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
/// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
/// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
/// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
/// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
/// SOFTWARE.
