/* Reuse the original tests and timing observer. The two suites have
 * different Board types. test_api.c wraps the candidate's calls in both. */
int lower_open(const char *path);
#ifdef ARCADE_TIMING
#define main oracle_main
#include "../idiom/probe.c"
#undef main
int main(int argc, char **argv)
{
	if (lower_open("build/lower/lower.bin")) return 2;
	return oracle_main(argc, argv);
}
#else
#define main records_main
#include "../idiom/records.c"
#undef main
int main(void)
{
	if (lower_open("build/lower/lower.bin")) return 2;
	return records_main();
}
#endif
