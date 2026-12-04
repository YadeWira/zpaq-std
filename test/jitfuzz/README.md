# The JIT against the interpreter

`jit/zs_jittest.inc` holds two tests of the ZPAQL JIT. They work the same for
both JITs, x86 (libzpaq's) and AArch64 (`jit/zs_jit_a64.inc`). They are only in
a test build:

    make CPPFLAGS=-DZS_JITTEST

The test build runs a test instead of the program when one of these is set:

- `ZS_JITTEST=seed,count` checks HCOMP programs alone. It makes random
  programs, loops included. It runs each one on the interpreter, with a step
  limit, and on the JIT, from the same machine state and with the same input.
  After each run, a, b, c, d, r, m, h and what OUT wrote must be the same, and
  if one side fails the other must fail too.
- `ZS_JITFUZZ=seed,count` checks whole blocks. Each block has:
  - a random COMP, with every component type and legal parameters;
  - an HCOMP and, one time in three, a PCOMP, both made of random
    instructions;
  - random data, from 0 bytes to 70 KB.

  Each block is compressed with the JIT and with the interpreter, and the two
  archives must be the same byte for byte. Then each archive is decompressed
  both ways and the two outputs must be the same. Without a PCOMP the output
  must also equal the input.

  These programs always end. Jumps only go forward, and only to the start of
  an instruction. Invalid instructions are included now and then, and both
  sides must fail on them.

Either test prints one line ending in `N DIFFERENT` and exits with a non-zero
code if N > 0. It also prints the first differences: the program bytes, and for
`ZS_JITFUZZ` the block header and the data seed. Set `ZS_JITTEST_V=1` or
`ZS_JITFUZZ_V=1` to print every case before it runs. Use this to find the case
that hangs or crashes.

`test/jitfuzz/run.sh <binary> <first seed> <seeds> <count> [jobs] [JITTEST|JITFUZZ]`
runs many seeds in parallel.

What the tests found:

- `ZS_JITTEST=1,20000`, program 19209, hung the x86 JIT. It is the regression
  test of that bug, as long as the generator does not change.
  - The program jumped into the middle of an instruction, so the same bytes
    were read as two different instructions.
  - libzpaq's JIT fuses a comparison with the jt/jf right after it, and then
    tests the CPU flags instead of f. It only checks that the jt/jf is not a
    jump target.
  - But a different instruction, read from the same bytes, can also fall
    through to that jt/jf. The jt/jf then tested flags that no comparison had
    set, and a loop that ends on the interpreter never ended on the JIT.
  - Now the fusion is skipped when any reachable instruction other than the
    comparison falls through to the jt/jf. Compiled ZPAQL never reads a byte
    two ways, so no real program assembles differently.
- The interpreter's `Predictor::train()` overflows a signed int
  (`error*dt[count]`), as libzpaq always has. UBSan reports it, but both sides
  wrap the same way, so it is not a JIT difference.

`test/ci/jit_check.sh <binary> test` runs both tests, a few seeds each. CI uses
it on the ARM64 runners, and on Linux x64 with an x86 test build.
