import java.util.*;
public class Main { // also try another class/file name
	static int P = 0;
	static int rec(int d) { return d == 0 ? 0 : rec(d - 1) + 1; }
	static void solve() {
		Scanner sc = new Scanner(System.in);
		long a = sc.nextLong(), b = sc.nextLong();
		System.out.println(a + b);
		if (P == 1) rec(1000000); // deep recursion
		if (P == 2) System.exit(1); // RTE?
		if (P == 3) throw new RuntimeException();
	}
	public static void main(String[] args) throws Exception {
		if (P >= 10) { P -= 10; solve(); return; } // no thread
		Thread t = new Thread(null, Main::solve, "", 1 << 28);
		t.start(); t.join(); // big stack: 256 MiB
	}
}
