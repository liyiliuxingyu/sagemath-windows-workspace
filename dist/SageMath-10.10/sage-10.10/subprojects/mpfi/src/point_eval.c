/* point_eval.c -- Evaluation of a function on a point interval.

Copyright 2026,
                     Spaces project, Inria Lorraine
                     and Salsa project, INRIA Rocquencourt,
                     and Arenaire project, Inria Rhone-Alpes, France
                     and Lab. ANO, USTL (Univ. of Lille),  France

This file is part of the MPFI Library.

The MPFI Library is free software; you can redistribute it and/or modify
it under the terms of the GNU Lesser General Public License as published by
the Free Software Foundation; either version 2.1 of the License, or (at your
option) any later version.

The MPFI Library is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU Lesser General Public
License for more details.

You should have received a copy of the GNU Lesser General Public License
along with the MPFI Library; see the file COPYING.LIB.  If not, write to
the Free Software Foundation, Inc., 51 Franklin St, Fifth Floor, Boston,
MA 02110-1301, USA. */

#include "mpfi-impl.h"

/* a = f([x, x]), x nonzero number, endpoints of a of the same precision.
   f is evaluated once: if inexact, RNDU(f(x)) = nextabove (RNDD(f(x))). */
int
mpfi_point_eval (mpfi_ptr a, mpfi_srcptr b,
                 int (*f) (mpfr_ptr, mpfr_srcptr, mpfr_rnd_t))
{
  int inex;

  inex = f (&(a->left), &(b->right), MPFI_RNDD); /* a may be b */

  if (mpfr_nan_p (&(a->left))) {
    mpfr_set_nan (&(a->right));
    MPFR_RET_NAN;
  }

  mpfr_set (&(a->right), &(a->left), MPFI_RNDU); /* exact: same precision */
  if (inex != 0)
    mpfr_nextabove (&(a->right));

  /* +0 as left endpoint, -0 as right endpoint */
  if (mpfr_zero_p (&(a->left)))
    mpfr_setsign (&(a->left), &(a->left), 0, MPFI_RNDU);
  if (mpfr_zero_p (&(a->right)))
    mpfr_setsign (&(a->right), &(a->right), 1, MPFI_RNDD);

  return inex != 0 ? MPFI_FLAGS_BOTH_ENDPOINTS_INEXACT
    : MPFI_FLAGS_BOTH_ENDPOINTS_EXACT;
}
