/* Test runner and front end for the shared SDL cabinet. */
#include "bridge.h"
#include <inttypes.h>
#include <stdlib.h>
#include <string.h>

int cabinet_main(int argc, char **argv);

static int batch(int count, char **dirs, FILE *log)
{
	static Board b;
	uint64_t frames = 0;
	if (!count) {
		fprintf(stderr, "lower: --batch needs at least one session\n");
		return 2;
	}
	if (log) fprintf(log, "session\tframe\tcycles\n");
	for (int i = 0; i < count; i++) {
		board_init(&b);
		lower_bind(&b);
		board_load_rom(&b, "build/pacman.bin");
		if (corpus_open_replay(&b, dirs[i])) return 2;
		while (b.frame_index < b.corpus.play_count && !b.mismatch) {
			uint64_t t = log ? l65_cycles() : 0;
			board_frame(&b);
			if (log && !b.mismatch)
				fprintf(log, "%s\t%u\t%" PRIu64 "\n", dirs[i], b.frame_index - 1,
				        l65_cycles() - t);
		}
		if (b.mismatch || fgetc(b.corpus.inputs) != EOF || ferror(b.corpus.inputs)) {
			fprintf(stderr, "%s: %s\n", dirs[i], b.mismatch ? b.corpus.mismatch_msg : "trailing inputs");
			return 1;
		}
		frames += b.frame_index;
		corpus_close(&b);
	}
	printf("%s\t%" PRIu64 "\t%" PRIu64 "\t%" PRIu64 "\n",
	       lower_limit < LF_FIRST ? "C" : lower_name(lower_limit),
	       lower_calls[lower_limit], frames, l65_cycles());
	return 0;
}

int main(int argc, char **argv)
{
	const char *bin = "build/lower/lower.bin";
	FILE *trace = NULL, *log = NULL;
	int i, audit = 0;
	for (i = 1; i < argc; i++) {
		if (!strcmp(argv[i], "--bin") && i + 1 < argc) {
			bin = argv[++i];
		} else if (!strcmp(argv[i], "--trace") && i + 1 < argc) {
			trace = fopen(argv[++i], "w");
			if (!trace) { perror(argv[i]); return 2; }
		} else if (!strcmp(argv[i], "--frame-log") && i + 1 < argc) {
			log = fopen(argv[++i], "w");
			if (!log) { perror(argv[i]); return 2; }
#ifndef LOWER_ONLY
		} else if (!strcmp(argv[i], "--through") && i + 1 < argc) {
			const char *name = argv[++i];
			lower_limit = !strcmp(name, "C") ? 0 : lower_find(name);
			if (lower_limit >= LF_COUNT || (lower_limit < LF_FIRST && strcmp(name, "C"))) {
				fprintf(stderr, "lower: no such entry %s\n", name);
				return 2;
			}
		} else if (!strcmp(argv[i], "--audit")) {
			audit = 1;
#endif
		} else break;
	}
	if (lower_open(bin)) return 2;
	l65_trace(trace);
	if (audit) lower_audit = lower_limit;
	if (i < argc && !strcmp(argv[i], "--selftest"))
		return lower_selftest();
	if (i < argc && !strcmp(argv[i], "--batch")) {
		int rc = batch(argc - i - 1, argv + i + 1, log);
		if (log && fclose(log)) { perror("frame log"); return 2; }
		return rc;
	}
	if (log) {
		fprintf(stderr, "lower: --frame-log requires --batch\n");
		return 2;
	}
	if (i < argc && !strcmp(argv[i], "--help")) {
		printf("Harness: [--bin FILE] [--trace FILE] [--selftest | [--frame-log FILE] --batch DIR ...]\n");
#ifndef LOWER_ONLY
		printf("Mixed build: [--through C|ROUTINE] [--audit]\n");
#endif
	}
	argv[i - 1] = argv[0];
	int rc = cabinet_main(argc - i + 1, argv + i - 1);
	if (trace) fclose(trace);
	return rc;
}
