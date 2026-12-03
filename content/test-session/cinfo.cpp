// Submit: Compile Error on purpose, read the compiler output.
// A macro shows its value if set, its own name if not.
#define S2(x) #x
#define S(x) S2(x)
#pragma message("gcc " __VERSION__ "; std " S(__cplusplus))
#pragma message("O " S(__OPTIMIZE__) "; NDEBUG " S(NDEBUG) \
	"; DEBUG " S(_GLIBCXX_DEBUG) "; JUDGE " S(ONLINE_JUDGE))
#pragma message("avx2 " S(__AVX2__) "; sse4.2 " S(__SSE4_2__) \
	"; popcnt " S(__POPCNT__) "; int128 " S(__SIZEOF_INT128__))
#pragma message("x86_64 " S(__x86_64__))
#error stop here (deliberate)
