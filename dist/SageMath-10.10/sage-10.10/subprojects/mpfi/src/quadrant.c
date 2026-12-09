/* quadrant.c -- Internal function for trigonometric functions.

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

/* returns in quad the integer part of the division of x by Pi/2        */
/* the result is exact                                                  */
/* the returned value is the precision required to perform the division */
mpfr_prec_t
mpfi_quadrant (mpz_ptr quad, mpfr_srcptr x)
{
/* Assumption: x is neither a NaN nor an Infinite */
  mpfr_prec_t prec;
  mpfr_t pi_lo, pi_hi, q_lo, q_hi;

  prec = mpfr_get_prec (x);

  if (MPFR_IS_ZERO(x)) {
    mpz_set_ui(quad, 0);
    return prec;
  }
  /* |x| < Pi/2 (also avoids underflow for tiny x) */
  if (mpfr_cmp_d (x, 0x1.921fb54442d18p0) < 0
      && mpfr_cmp_d (x, -0x1.921fb54442d18p0) > 0) {
    mpz_set_si (quad, mpfr_sgn (x) > 0 ? 0 : -1);
    return prec;
  }

  /* only the integer part of x / (Pi/2) is needed */
  prec = BITS_PER_MP_LIMB;
  if (mpfr_get_exp (x) > 0)
    prec += mpfr_get_exp (x);

  mpfr_init2 (pi_lo, prec);
  mpfr_init2 (pi_hi, prec);
  mpfr_init2 (q_lo, prec);
  mpfr_init2 (q_hi, prec);

  for (;;) {
    /* [pi_lo, pi_hi] contains Pi/2 */
    mpfr_const_pi (pi_lo, MPFI_RNDD);
    mpfr_div_2ui (pi_lo, pi_lo, 1, MPFI_RNDD); /* exact */
    mpfr_set (pi_hi, pi_lo, MPFI_RNDU);
    mpfr_nextabove (pi_hi);                    /* Pi is not representable */

    /* [q_lo, q_hi] contains x / (Pi/2) */
    if (mpfr_sgn (x) > 0) {
      mpfr_div (q_lo, x, pi_hi, MPFI_RNDD);
      mpfr_div (q_hi, x, pi_lo, MPFI_RNDU);
    }
    else {
      mpfr_div (q_lo, x, pi_lo, MPFI_RNDD);
      mpfr_div (q_hi, x, pi_hi, MPFI_RNDU);
    }
    mpfr_floor (q_lo, q_lo);
    mpfr_floor (q_hi, q_hi);

    if (mpfr_equal_p (q_lo, q_hi))
      break;

    /* x is close to a multiple of Pi/2: increase the precision */
    prec += prec / 2;
    mpfr_set_prec (pi_lo, prec);
    mpfr_set_prec (pi_hi, prec);
    mpfr_set_prec (q_lo, prec);
    mpfr_set_prec (q_hi, prec);
  }

  mpfr_get_z (quad, q_lo, MPFR_RNDN); /* exact */

  mpfr_clear (pi_lo);
  mpfr_clear (pi_hi);
  mpfr_clear (q_lo);
  mpfr_clear (q_hi);

  return prec;
}
