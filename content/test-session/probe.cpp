// Type once; per submission change only P (and X): see table
// solve() must print with cout. Local: g++ -DP=13 probe.cpp
#include <bits/stdc++.h>
#include <unistd.h>
using namespace std;
#ifndef P
#define P 0 // probe number
#endif
#ifndef X
#define X 1.0 // parameter: seconds, MiB, ...
#endif

void solve() { // replace with the test problem's solution
	long long a, b;
	cin >> a >> b;
	cout << a + b << '\n';
}

string s, t; // s = correct output
void busy(double sec) {
	while (double(clock()) < sec * CLOCKS_PER_SEC);
}
[[noreturn]] void out(int v) { // 0 AC, 1 WA, 2 RTE, 3 TLE
	cout << s << (v == 1 ? "0\n" : "") << flush;
	if (v == 3) busy(1e9);
	exit(v == 2);
}
int rec(int d) { // uses ~1 KiB of stack per level
	volatile char b[1000]; b[0] = 1;
	return d ? rec(d - 1) + b[0] : 0;
}
double bench() { // CPU seconds; also printed to stderr
	clock_t c0 = clock(); unsigned h = 1;
	if (P == 30) for (int i = 0; i < 3e8; i++) h = h * 31 + i;
	if (P == 31) { // random memory access, 64 MiB
		vector<unsigned> a(1 << 24);
		for (int i = 0; i < 5e7; i++)
			a[(h = h * 747796405 + 1) >> 8]++;
		h += a[h >> 8];
	}
	if (P == 32) { // sort 5e6 ints
		vector<unsigned> a(5000000);
		for (auto& x : a) x = h = h * 747796405 + 1;
		sort(a.begin(), a.end()), h += a[h % a.size()];
	}
	volatile unsigned sink = h; (void)sink;
	double sec = double(clock() - c0) / CLOCKS_PER_SEC;
	cerr << "time " << sec << endl;
	return sec;
}

int main() {
	stringstream ss; auto old = cout.rdbuf(ss.rdbuf());
	solve(); cout.rdbuf(old); s = ss.str();
	switch (P) {
	case 1: out(1); // extra token "0" at the end
	case 2: return 0; // no output at all
	case 3: // extra spaces and blank lines everywhere
		for (char c : s) t += c == ' ' ? "   " : c == '\n' ?
			" \n\n" : string(1, c);
		s = "\n " + t; break;
	case 4: // no newline at the end
		while (!s.empty() && s.back() == '\n') s.pop_back();
		break;
	case 5: // Windows line endings
		for (char c : s) t += c == '\n' ? "\r\n" : string(1, c);
		s = t; break;
	case 6: for (char& c : s) c = (char)toupper(c); break;
	case 7: for (char& c : s) c = (char)tolower(c); break;
	case 25: out(!__builtin_cpu_supports("avx2")); // edit me
	case 26: out(!ifstream("data.txt")); // extra submitted file
	case 27: out(thread::hardware_concurrency() > 1);
	case 30: case 31: case 32: { // t = time / X:
		double t = bench() / X; // <=1 AC, <=1.5 WA, <=2 RTE
		out(t <= 1 ? 0 : t <= 1.5 ? 1 : t <= 2 ? 2 : 3);
	}
	}
	cout << s << flush; // correct output, then:
	switch (P) {
	case 10: return 1;
	case 11: assert(0); break; // AC => NDEBUG is set!
	case 12: throw 1;
	case 13: *(volatile int*)0 = 0; break;
	case 14: { volatile int a = 1, z = 0; return a / z; }
	case 15: return rec(int(X * 1024)) < 0; // X MiB of stack
	case 16: { // X MiB of heap, all touched
		static vector<char> v;
		v.assign(size_t(X * 1048576.0), 1);
		return v.back() - 1; }
	case 17: busy(X); break; // X s of CPU (X=0.1: clock ok?)
	case 18: this_thread::sleep_for(chrono::duration<double>(X));
		break; // X s of wall time, no CPU
	case 19: case 20: { // X MiB of spaces to stdout / stderr
		string z(1 << 20, ' '); z.back() = '\n';
		for (int i = 0; i < X; i++) (P == 19 ? cout : cerr) << z;
		break; }
	case 21: return fork() < 0; // forbidden syscall?
	case 22: return system("true") != 0;
	}
}
