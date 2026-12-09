/* div_fr.c -- Divide an interval.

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
mpfi_div_fr (mpfi_ptr a, mpfi_srcptr b, mpfr_srcptr c)
{
  mpfr_t tmp;
  mpfr_ptr dst;
  mpfr_srcptr bl, br;
  int inexact_left, inexact_right, inexact = 0;

  if (MPFI_NAN_P (b) || mpfr_nan_p (c)) {
    mpfr_set_nan (&(a->left));
    mpfr_set_nan (&(a->right));
    MPFR_RET_NAN;
  }

  if (mpfr_zero_p (c)) {
    /* rare case: same results as mpfi_div (a, b, [+0, -0]) */
    mpfi_t tmpi;
    mpfi_init2 (tmpi, MPFR_PREC_MIN);
    mpfi_set_ui (tmpi, 0);
    inexact = mpfi_div (a, b, tmpi);
    mpfi_clear (tmpi);
    if (MPFI_NAN_P (a))
      MPFR_RET_NAN;
    return inexact;
  }

  /* same results as mpfi_div (a, b, [c, c]), without the temporary interval */
  if (mpfr_sgn (c) > 0) {                  /* a = [bl/c, br/c] */
    bl = &(b->left);  br = &(b->right);
  }
  else {                                   /* a = [br/c, bl/c] */
    bl = &(b->right); br = &(b->left);
  }

  dst = &(a->left);
  if ((a == b && mpfr_sgn (c) < 0) || c == &(a->left) || c == &(a->right)) {
    /* a shares data with an operand still to be read */
    mpfr_init2 (tmp, mpfr_get_prec (&(a->left)));
    dst = tmp;
  }
  inexact_left = mpfr_div (dst, bl, c, MPFI_RNDD);
  inexact_right = mpfr_div (&(a->right), br, c, MPFI_RNDU);
  if (dst != &(a->left)) {
    mpfr_swap (&(a->left), tmp); /* same precision */
    mpfr_clear (tmp);
  }

  if (MPFI_NAN_P (a))
    MPFR_RET_NAN;

  if (inexact_left)
    inexact += 1;
  if (inexact_right)
    inexact += 2;

  /* do not allow -0 as lower bound */
  if (mpfr_zero_p (&(a->left)) && mpfr_signbit (&(a->left))) {
    mpfr_neg (&(a->left), &(a->left), MPFI_RNDU);
  }
  /* do not allow +0 as upper bound */
  if (mpfr_zero_p (&(a->right)) && !mpfr_signbit (&(a->right))) {
    mpfr_neg (&(a->right), &(a->right), MPFI_RNDD);
  }

  return inexact;
}
