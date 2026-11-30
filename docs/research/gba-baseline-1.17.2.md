# GBA regression baseline, expansion/1.17.2

Run on 2026-11-29 in WSL2 Ubuntu 24.04 with `gcc-arm-none-eabi` 13.2.1 and
the bundled `tools/mgba/mgba-rom-test` (mGBA 0.11-7856-dbffb46c4), using
`make -j32 check` in a worktree of the tag, with none of this repository's
changes (`docs/UPGRADING.md`, step 1). Wall time about 3 minutes including
the test ELF build. Exit code 0. The ROM of the same worktree (`make`) has
the sha1 `c5eabb9bca66e218063a623e3dcd0d357f4e68d5`.

| Result | Count |
|---|---|
| PASSED | 5429 |
| KNOWN_FAILING | 19 |
| EXPECT_FAILING | 9 |
| TO_DO | 419 |
| TOTAL | 5876 |

Against 1.17.1 (`gba-baseline-1.17.1.md`): 14 tests more, 15 more passed,
one more known failing, two fewer to-do.

Two tests report CRASH as their expected result (`Tests resume after
CRASH`, `fatalf counts as CRASH`). These are the native suite's target
numbers: gate (b) passes when the native run reports the same per-test
results as this table. The full log of the run is not checked in; rerun
`make check` to regenerate it.

The same day `TEST=1 make -j16 check` on the merged tree (the tag with this
repository's guarded changes) gave the same 5876 tests with the same
results, compared test by test with
`platform/test_runner/compare_suite_results.sh`, and `make` gave the same
ROM.
