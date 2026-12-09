/* rec_sqrt.c -- Inverse of the square root of an interval.

Copyright 1999, 2000, 2001, 2002, 2003, 2004, 2005, 2010, 2019, 2020, 2021, 2022, 2023, 2024
                     Spaces project, Inria Lorraine
                     and Salsa project, INRIA Rocquencourt,
                     and Arenaire then AriC project, Inria Rhone-Alpes, France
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
mpfi_rec_sqrt (mpfi_ptr a, mpfi_srcptr b)
{
  mpfr_t tmp;
  mpfr_ptr dst;
  int inexact_left, inexact_right, inexact=0;

  MPFI_POINT_SHORTCUT (a, b, mpfr_rec_sqrt);

  if ( MPFI_NAN_P (b) ) {
    mpfr_set_nan (&(a->left));
    mpfr_set_nan (&(a->right));
    MPFR_RET_NAN;
  }
  else {
    dst = &(a->right);
    if (a == b) {
      /* a shares data with an operand still to be read */
      mpfr_init2 (tmp, mpfr_get_prec (&(a->right)));
      dst = tmp;
    }
    /* if b is (partially) negative, the left bound will be a NaN */
    /* it is handled by MPFR */
    inexact_right = mpfr_rec_sqrt (dst, &(b->left), MPFI_RNDU);
    inexact_left = mpfr_rec_sqrt (&(a->left), &(b->right), MPFI_RNDD);
    if (dst != &(a->right)) {
      mpfr_swap (&(a->right), tmp); /* same precision */
      mpfr_clear (tmp);
    }

    /* if ( mpfi_is_zero(b) ) { */
      /* if b is [0-, 0+], mpfr_rec_sqrt returns +Inf for both bounds */
      /* the left endpoint must be changed to -Inf.             */
      /* The result is [-oo, +oo] and both endpoints are exact. */
      /* mpfr_set_inf (&(a->left), -1); */
      /* mpfr_set_inf (&(a->right), 1); */
    /* } */
  
    if ( MPFI_NAN_P (a) ) {
      mpfr_set_nan (&(a->left));
      mpfr_set_nan (&(a->right));
      MPFR_RET_NAN;
    }

    /* Not sure this is needed, to be checked later */
    /* do not allow -0 as lower bound */
    if (mpfr_zero_p (&(a->left)) && mpfr_signbit (&(a->left))) {
      mpfr_neg (&(a->left), &(a->left), MPFI_RNDU);
    }
    /* do not allow +0 as upper bound */
    if (mpfr_zero_p (&(a->right)) && !mpfr_signbit (&(a->right))) {
      mpfr_neg (&(a->right), &(a->right), MPFI_RNDD);
    }


    if (inexact_left)
      inexact += 1;
    if (inexact_right)
      inexact += 2;

    return inexact;
  }
}

