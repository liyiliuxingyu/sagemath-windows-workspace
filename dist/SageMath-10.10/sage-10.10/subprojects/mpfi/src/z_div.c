/* z_div.c -- Divide an integer by an interval.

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
mpfi_z_div (mpfi_ptr a, mpz_srcptr b, mpfi_srcptr c)
{
  mpfr_t tmp;
  int inexact = 0;

  if (MPFI_NAN_P (c)) {
    mpfr_set_nan (&(a->left));
    mpfr_set_nan (&(a->right));
    MPFR_RET_NAN;
  }

  if (MPFI_HAS_ZERO (c)) {    /* a = ]-oo, +oo [ */
    mpfr_set_inf (&(a->left), -1);
    mpfr_set_inf (&(a->right), 1);
    return inexact;
  }

  if (mpz_sgn (b) == 0) {    /* a = [-0, +0] */
    mpfi_set_ui (a, 0);
    return inexact;
  }

  /* b is converted exactly, so that the result is correctly rounded */
  {
    mpfr_prec_t prec = mpz_sizeinbase (b, 2);
    if (prec < MPFR_PREC_MIN)
      prec = MPFR_PREC_MIN;
    mpfr_init2 (tmp, prec);
    mpfr_set_z (tmp, b, MPFR_RNDN); /* exact */
    inexact = mpfi_fr_div (a, tmp, c);
    mpfr_clear (tmp);
  }
  return inexact;
}
