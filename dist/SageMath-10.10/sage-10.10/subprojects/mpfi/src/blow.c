/* blow.c -- Interval blow.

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

/* keeps the same center and multiplies the radius by (1+|fact|):
   y = [x->left - |fact|*r, x->right + |fact|*r] where r = rad (x) */

int
mpfi_blow (mpfi_ptr y, mpfi_srcptr x, double fact)
{
  mpfr_t radius;
  int inex_rad, inex_left, inex_right;
  int inexact = 0;

  if (MPFI_NAN_P (x) || fact != fact) {
    mpfr_set_nan (&(y->left));
    mpfr_set_nan (&(y->right));
    MPFR_RET_NAN;
  }

  if (!mpfr_number_p (&(x->left)) || !mpfr_number_p (&(x->right))) {
    /* no definite center */
    if (mpfr_inf_p (&(x->left)) && mpfr_number_p (&(x->right))) {
      mpfr_set_inf (&(y->left), -1);
      mpfr_set_nan (&(y->right));
    }
    else if (mpfr_number_p (&(x->left)) && mpfr_inf_p (&(x->right))) {
      mpfr_set_nan (&(y->left));
      mpfr_set_inf (&(y->right), +1);
    }
    else {
      mpfr_set_nan (&(y->left));
      mpfr_set_nan (&(y->right));
    }
    MPFR_RET_NAN;
  }

  if (mpfr_equal_p (&(x->left), &(x->right)) || fact == 0.0) {
    /* x is a singleton, or the radius is unchanged */
    return mpfi_set (y, x);
  }

  mpfr_init2 (radius, mpfi_get_prec (x));

  /* radius >= |fact| * (x->right - x->left) / 2 */
  inex_rad = mpfr_sub (radius, &(x->right), &(x->left), MPFI_RNDU);
  inex_rad |= mpfr_mul_d (radius, radius, fact < 0.0 ? -fact : fact, MPFI_RNDU);
  inex_rad |= mpfr_div_2ui (radius, radius, 1, MPFI_RNDU);

  inex_left = mpfr_sub (&(y->left), &(x->left), radius, MPFI_RNDD);
  inex_right = mpfr_add (&(y->right), &(x->right), radius, MPFI_RNDU);

  mpfr_clear (radius);

  if ( MPFI_NAN_P (y) )
    MPFR_RET_NAN;

  /* do not allow -0 as lower bound */
  if (mpfr_zero_p (&(y->left)) && mpfr_signbit (&(y->left))) {
    mpfr_neg (&(y->left), &(y->left), MPFI_RNDU);
  }
  /* do not allow +0 as upper bound */
  if (mpfr_zero_p (&(y->right)) && !mpfr_signbit (&(y->right))) {
    mpfr_neg (&(y->right), &(y->right), MPFI_RNDD);
  }

  if (inex_rad || inex_left)
    inexact += 1;
  if (inex_rad || inex_right)
    inexact += 2;

  return inexact;
}
