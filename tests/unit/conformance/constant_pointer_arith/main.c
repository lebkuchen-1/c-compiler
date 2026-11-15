// BUG: integer-address pointer constants lost element scaling in folding.
// C11: 6.5.6p8-9; integer-address ICEs and empty/void arithmetic are compiler extensions.
// EXPECT: pointer folding passed; no memory at integer addresses is dereferenced.

#include <stdio.h>
struct big { char bytes[24]; };
struct empty {};
static int *g = (int *)4096 + 1;
static int *h = 1 + (int *)4096;
static int *minus = (int *)4096 - 1;
static long difference = (int *)4104 - (int *)4096;
static long negative = (int *)4096 - (int *)4104;
static struct big *b = (struct big *)0 + 2;
static int array[6];
static int *symbol = array + 2;
static int *commuted = 2 + array;
static long symbol_diff = &array[4] - &array[1];
static unsigned long byte_add = (unsigned long)&array[0] + 4;
static unsigned long byte_commuted = 4 + (unsigned long)&array[0];
static unsigned long byte_sub = (unsigned long)&array[2] - 4;
static long byte_diff = (unsigned long)&array[3] - (unsigned long)&array[1];
static int *nested = ((int *)4096 + 2) - 1;
static unsigned long member = (unsigned long)&(((struct big *)4096 + 2)->bytes[3]);
_Static_assert((unsigned long)((int *)4096 + 1) == 4100, "pointer add");
_Static_assert((unsigned long)((int *)0 + 1) == 4, "zero base");
_Static_assert((unsigned long)((struct big *)0 + 2) == 48, "struct stride");
_Static_assert((unsigned long)(1 + (int *)4096) == 4100, "commuted add");
_Static_assert((unsigned long)((int *)4096 - 1) == 4092, "pointer sub");
_Static_assert((int *)4104 - (int *)4096 == 2, "difference");
_Static_assert((int *)4096 - (int *)4104 == -2, "negative difference");
_Static_assert((unsigned long)((int (*)[3])4096 + 2) == 4120, "array stride");
_Static_assert((unsigned long)((void *)4096 + 2) == 4098, "void extension");
_Static_assert((unsigned long)((struct empty *)4096 + 2) == 4096, "empty extension");
_Static_assert((struct empty *)4104 - (struct empty *)4096 == 0, "empty difference");
_Static_assert((unsigned long)&(((struct big *)4096 + 2)->bytes[3]) == 4147, "address evaluator");
_Static_assert(sizeof(*((int *)4096 + 1)) == 4, "preserve pointer type");
_Static_assert((unsigned long)((const int *)4096 + -2) == 4088, "qualified negative");
_Static_assert((unsigned long)((int *)4096 + 2ULL) == 4104, "wide offset");
static unsigned long folded(void) { return (unsigned long)(((int *)4096 + 2) - 1); }
static int label(unsigned long n) { switch(n) { case (unsigned long)((int *)4096 + 1): return 1; default: return 0; } }
int main(void) {
  int *volatile runtime = (int *)4096;
  if ((unsigned long)g != 4100 || g != h || (unsigned long)minus != 4092) return 1;
  if (difference != 2 || negative != -2 || (unsigned long)b != 48) return 2;
  if (symbol != &array[2] || commuted != symbol || symbol_diff != 3) return 3;
  if (nested != g || member != 4147 || folded() != 4100 || !label(4100)) return 4;
  if (runtime + 1 != g || runtime - 1 != minus || ((int *)4104 - runtime) != difference) return 5;
  if ((unsigned long)&((int *)4096)[1] != 4100 || (unsigned long)((char *)4096 + 1) != 4097) return 6;
  if (byte_add != (unsigned long)&array[1] || byte_commuted != byte_add || byte_sub != byte_add || byte_diff != 8) return 7;
  puts("pointer folding passed");
  return 0;
}
