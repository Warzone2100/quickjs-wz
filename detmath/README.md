# detmath

Math functions (`sin()`, `pow()`, `exp()`, etc) that return the same results on every platform.

The results of the C math library depend on the library and the CPU.
In Warzone 2100, every client in a multiplayer game runs the rules and map scripts, so their results have to be the same.

NOTE: On 32-bit x86, GCC needs `-msse2 -mfpmath=sse`. The results may differ with the excess precision of the x87 FPU.

## Contents

- `detmath.h`, `detmath.cpp`: The C interface, and `hypot()`.
- `v8/`: V8's port of fdlibm. `ieee754.cc` and `ieee754.h` are unmodified copies from
  [V8](https://github.com/v8/v8) commit `d213b3bbc0ecf17ccd2849fdef3bccb1946b01b3` (the 12.8 branch).
  Newer versions of V8 use LLVM's libc instead.
- `shim/`: Replacements for the other V8 headers that those files include.

## Changing this

If a result changes, builds may desync with older ones, and map scripts may generate different maps.
`tests/test-math.js` checks the results.
