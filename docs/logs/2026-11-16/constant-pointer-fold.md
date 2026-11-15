# Constant pointer arithmetic folding

Owner-authorized 2026-11-16 port from E-owned toolchain, Workflow task
01a1e00b-9a9d-7a89-884c-c96df4205c93 in netguc. wasm-posix remains read-only.
Base c-compiler: ceeaa2df06f63b95e77c442819e659062783804e.

Contract violation: C11 6.5.6 element scaling and pointer-difference division.
The integer-address examples use compiler extensions; they never dereference
invented addresses. Native pointer variables already scaled correctly.

ConstEval.binary used usual integer arithmetic on pointer-typed Item values.
constEvalExpr also scaled by value descriptor kind instead of operand type, so
cast integer pointers missed scaling in static data. Both now use pointerBinary.
Integer-address results stay non-relocatable; symbol addresses retain relocation
information. Parser/ICE, inliner, constEvalAddrInt leaves and static initialization
share scaling. GNU void/function stride 1 and empty-struct stride 0 are preserved.

Regression test was committed separately before the fix. Original compiler fails
13 static assertions. Fixed compiler passes the new test and the complete Node
unit run: 851 passed, 0 failed, 3 skipped out of 854 (two workers). Those skips
are runner fallbacks, not passes. The repository's diff gate is being run separately
and its outcome is not inferred from the unit result. No gucOS deployment requested.
