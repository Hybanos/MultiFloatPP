notes: 
 - compil flag `-ffp-contract=off` needed to prevent GCC from breaking commutativity of `fp/mul.hpp`
 - check for an implmentation of FMA for multifloats (needed for recursive twoprods ?)

todo:
 - test against ref libs (__floatxxx + MPFR)
 - benchmarks