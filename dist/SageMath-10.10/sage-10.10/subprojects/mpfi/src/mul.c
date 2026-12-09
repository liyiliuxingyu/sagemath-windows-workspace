/* mul.c -- Multiply two intervals.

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
mpfi_mul (mpfi_ptr a, mpfi_srcptr b, mpfi_srcptr c)
{
  mpfr_t t1, t2;
  mpfr_srcptr l1, l2, r1, r2; /* a = [l1*l2, r1*r2] (single product case) */
  int inexact_left, inexact_right;
  int inexact = 0;
  int alias = (a == b || a == c);

  /* Handling the NaN cases */
  if ( MPFI_NAN_P (b) || MPFI_NAN_P (c) )
    {
      mpfr_set_nan (&(a->left));
      mpfr_set_nan (&(a->right));
      MPFR_RET_NAN;
    }

  /* Handling the case where one operand is 0, in order */
  /* to avoid problems with 0 * an infinite interval    */
  if (MPFI_IS_ZERO (b)) {
    return (mpfi_set (a, b));
  }
  if (MPFI_IS_ZERO (c)) {
    return (mpfi_set (a, c));
  }

  if (mpfr_sgn (&(b->left)) >= 0) {
    if (mpfr_sgn (&(c->left)) >= 0) {
      /* b nonnegative and c nonnegative */
      l1 = &(b->left);  l2 = &(c->left);
      r1 = &(b->right); r2 = &(c->right);
    }
    else if (mpfr_sgn (&(c->right)) <= 0) {
      /* b nonnegative and c non-positive */
      l1 = &(b->right); l2 = &(c->left);
      r1 = &(b->left);  r2 = &(c->right);
    }
    else {
      /* b nonnegative and c overlapping 0 */
      l1 = &(b->right); l2 = &(c->left);
      r1 = &(b->right); r2 = &(c->right);
    }
  }
  else if (mpfr_sgn (&(b->right)) <= 0) {
    /* b non-positive */
    if (mpfr_sgn (&(c->left)) >= 0) {
      /* b non-positive and c nonnegative */
      l1 = &(b->left);  l2 = &(c->right);
      r1 = &(b->right); r2 = &(c->left);
    }
    else if (mpfr_sgn (&(c->right)) <= 0) {
      /* b non-positive and c non-positive */
      l1 = &(b->right); l2 = &(c->right);
      r1 = &(b->left);  r2 = &(c->left);
    }
    else {
      /* b non-positive and c overlapping 0 */
      l1 = &(b->left); l2 = &(c->right);
      r1 = &(b->left); r2 = &(c->left);
    }
  }
  else {
    /* b overlapping 0 */
    if (mpfr_sgn (&(c->left)) >= 0) {
      /* b overlapping 0 and c nonnegative  */
      l1 = &(b->left);  l2 = &(c->right);
      r1 = &(b->right); r2 = &(c->right);
    }
    else if (mpfr_sgn (&(c->right)) <= 0) {
      /* b overlapping 0 and c non-positive */
      l1 = &(b->right); l2 = &(c->left);
      r1 = &(b->left);  r2 = &(c->left);
    }
    else {
      /* b overlapping 0 and c overlapping 0:
         a = [min (bl*cr, br*cl), max (bl*cl, br*cr)] */
      int inexact_tmp, cmp;
      mpfr_ptr left;

      mpfr_init2 (t1, mpfr_get_prec (&(a->left)));
      if (alias) {
        /* Beware the case where the result is one of the operands! */
        mpfr_init2 (t2, mpfr_get_prec (&(a->left)));
        left = t2;
      }
      else
        left = &(a->left);

      inexact_left = mpfr_mul (left, &(b->left), &(c->right), MPFI_RNDD);
      inexact_tmp = mpfr_mul (t1, &(b->right), &(c->left), MPFI_RNDD);
      cmp = mpfr_cmp (t1, left);
      if (cmp < 0) {
        mpfr_swap (t1, left); /* same precision */
        inexact_left = inexact_tmp;
      }
      else if (cmp == 0) /* exact if one of the products is exact */
        inexact_left = inexact_left && inexact_tmp;

      /* now t1 is free, left is final */
      mpfr_set_prec (t1, mpfr_get_prec (&(a->right)));
      inexact_tmp = mpfr_mul (t1, &(b->left), &(c->left), MPFI_RNDU);
      inexact_right = mpfr_mul (&(a->right), &(b->right), &(c->right), MPFI_RNDU);
      cmp = mpfr_cmp (t1, &(a->right));
      if (cmp > 0) {
        mpfr_swap (&(a->right), t1); /* same precision */
        inexact_right = inexact_tmp;
      }
      else if (cmp == 0)
        inexact_right = inexact_right && inexact_tmp;

      if (alias) {
        mpfr_swap (&(a->left), t2); /* same precision */
        mpfr_clear (t2);
      }
      mpfr_clear (t1);
      goto end;
    }
  }

  if (alias) {
    /* the left endpoint is computed in a temporary, as the operand it
       overwrites may be needed for the right endpoint */
    mpfr_init2 (t1, mpfr_get_prec (&(a->left)));
    inexact_left = mpfr_mul (t1, l1, l2, MPFI_RNDD);
    inexact_right = mpfr_mul (&(a->right), r1, r2, MPFI_RNDU);
    mpfr_swap (&(a->left), t1); /* same precision */
    mpfr_clear (t1);
  }
  else {
    inexact_left = mpfr_mul (&(a->left), l1, l2, MPFI_RNDD);
    inexact_right = mpfr_mul (&(a->right), r1, r2, MPFI_RNDU);
  }

 end:
  /* no need to check to sign of an endpoint equal to 0, it should be OK */
  if (inexact_left)
    inexact += 1;
  if (inexact_right)
    inexact += 2;

  return inexact;
}
