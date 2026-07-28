/*
 * Standalone benchmark harness for verifying the test_random() PRNG
 * optimization in t_ringbuf.c (clap-src-opt/20260724-180348).
 *
 * This file is identical in the "before" and "after" trees; only the
 * behavior of test_fast_random()/random() inside t_ringbuf.c (included
 * below) differs between the two commits being compared.
 *
 * We #include t_ringbuf.c directly (renaming its main()) so that we can
 * reuse its static setup helpers (test_wraparound/test_multi/test_overlap)
 * and time only test_random(), which contains the 50M-iteration hot loop
 * that the optimization targets.
 */

#define main t_ringbuf_main
#include "t_ringbuf.c"
#undef main

#include <time.h>

int
main(void)
{
	struct timespec start, end;
	double secs;

	ringbuf_get_sizes(MAX_WORKERS, &ringbuf_obj_size, NULL);

	/* Warm up / establish invariants exercised before test_random(). */
	test_wraparound();
	test_multi();
	test_overlap();

	clock_gettime(CLOCK_MONOTONIC, &start);
	test_random();
	clock_gettime(CLOCK_MONOTONIC, &end);

	secs = (double)(end.tv_sec - start.tv_sec) +
	    (double)(end.tv_nsec - start.tv_nsec) / 1e9;

	printf("PERF_TIME_SEC=%f\n", secs);
	return 0;
}
