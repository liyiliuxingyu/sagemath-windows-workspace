/* sqr.c -- Square of an interval.

Copyright 1999, 2000, 2001, 2002, 2003, 2004, 2005, 2010,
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

int
mpfi_sqr (mpfi_ptr a, mpfi_srcptr u)
{
  mpfr_t tmp;
  mpfr_ptr dst;
  int inexact_left, inexact_right, inexact=0;

  if ( MPFI_NAN_P (u) ) {
    mpfr_set_nan (&(a->left));
    mpfr_set_nan (&(a->right));
    MPFR_RET_NAN;
  }
  if (mpfr_sgn (&(u->left)) >= 0) {
      /* u nonnegative */
      inexact_left = mpfr_sqr (&(a->left), &(u->left), MPFI_RNDD);
      inexact_right = mpfr_sqr (&(a->right), &(u->right), MPFI_RNDU);
  }
  else {
    if (mpfr_sgn (&(u->right)) <= 0) {
      /* u non-positive -> beware the case where a = u */
      dst = &(a->right);
      if (a == u) {
        /* a shares data with an operand still to be read */
        mpfr_init2 (tmp, mpfr_get_prec (&(a->right)));
        dst = tmp;
      }
      inexact_right = mpfr_sqr (dst, &(u->left), MPFI_RNDU);
      inexact_left = mpfr_sqr (&(a->left), &(u->right), MPFI_RNDD);
      if (dst != &(a->right)) {
        mpfr_swap (&(a->right), tmp); /* same precision */
        mpfr_clear (tmp);
      }
    }
    else {
      /* inf = 0, sup = max of the squares of the endpoints of u */
      if (mpfr_cmp_abs (&(u->left), &(u->right)) <= 0) {
        inexact_right =
          mpfr_sqr (&(a->right), &(u->right), MPFI_RNDU);
      }
      else {
        inexact_right =
          mpfr_sqr (&(a->right), &(u->left), MPFI_RNDU);
      }
      inexact_left = mpfr_set_si (&(a->left), (long)0, MPFI_RNDD);
    }
  }

  /* The NaN case has already been handled */
  if (inexact_left)
    inexact += 1;
  if (inexact_right)
    inexact += 2;

  /* do not allow +0 as upper bound */
  if (mpfr_zero_p (&(a->right)) && !mpfr_signbit (&(a->right))) {
    mpfr_neg (&(a->right), &(a->right), MPFI_RNDD);
  }

  return inexact;
}
