/* atan2.c -- Arc tangent of two intervals.

Copyright 2009, 2010,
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
mpfi_atan2 (mpfi_ptr a, mpfi_srcptr b, mpfi_srcptr c)
{
  int inexact_left, inexact_right, inexact=0;
  mpfi_t tmp;
  mpfi_ptr r;

  if ( MPFI_NAN_P (b) || MPFI_NAN_P (c) ) {
    mpfr_set_nan (&(a->left));
    mpfr_set_nan (&(a->right));
    MPFR_RET_NAN;
  }

  r = a;
  if (a == b || a == c) {
    /* a is also an operand: compute in a temporary with a's precisions */
    mpfr_init2 (&(tmp->left), mpfr_get_prec (&(a->left)));
    mpfr_init2 (&(tmp->right), mpfr_get_prec (&(a->right)));
    r = tmp;
  }

  if (MPFI_IS_POS (b)) {
    if (MPFI_IS_POS (c)) {
      inexact_left = mpfr_atan2 (&(r->left), &(b->left), &(c->right), MPFI_RNDD);
      inexact_right = mpfr_atan2 (&(r->right), &(b->right), &(c->left), MPFI_RNDU);
    }
    else if (MPFI_IS_NEG (c)) {
      inexact_left = mpfr_atan2 (&(r->left), &(b->right), &(c->right), MPFI_RNDD);
      inexact_right = mpfr_atan2 (&(r->right), &(b->left), &(c->left), MPFI_RNDU);
    }
    else if (MPFI_IS_NULL (c)) {
      /* c = [+0, -0]: smallest angle is atan2(b->left, +0), largest is
         atan2(b->left, -0) (= Pi when b->left = +0) */
      inexact_left = mpfr_atan2 (&(r->left), &(b->left), &(c->left), MPFI_RNDD);
      inexact_right = mpfr_atan2 (&(r->right), &(b->left), &(c->right), MPFI_RNDU);
    }
    else {
      inexact_left = mpfr_atan2 (&(r->left), &(b->left), &(c->right), MPFI_RNDD);
      inexact_right = mpfr_atan2 (&(r->right), &(b->left), &(c->left), MPFI_RNDU);
    }
  }
  else if (MPFI_IS_NEG (b)) {
    if (MPFI_IS_POS (c)) {
      inexact_left = mpfr_atan2 (&(r->left), &(b->left), &(c->left), MPFI_RNDD);
      inexact_right = mpfr_atan2 (&(r->right), &(b->right), &(c->right), MPFI_RNDU);
    }
    else if (MPFI_IS_NEG (c)) {
      inexact_left = mpfr_atan2 (&(r->left), &(b->right), &(c->left), MPFI_RNDD);
      inexact_right = mpfr_atan2 (&(r->right), &(b->left), &(c->right), MPFI_RNDU);
    }
    else if (MPFI_IS_NULL (c)) {
      /* c = [+0, -0]: smallest angle is atan2(b->right, -0) (= -Pi when
         b->right = -0), largest is atan2(b->right, +0) */
      inexact_left = mpfr_atan2 (&(r->left), &(b->right), &(c->right), MPFI_RNDD);
      inexact_right = mpfr_atan2 (&(r->right), &(b->right), &(c->left), MPFI_RNDU);
    }
    else {
      inexact_left = mpfr_atan2 (&(r->left), &(b->right), &(c->left), MPFI_RNDD);
      inexact_right = mpfr_atan2 (&(r->right), &(b->right), &(c->right), MPFI_RNDU);
    }
  }
  else {
    if (MPFI_IS_POS (c)) {
      inexact_left = mpfr_atan2 (&(r->left), &(b->left), &(c->left), MPFI_RNDD);
      inexact_right = mpfr_atan2 (&(r->right), &(b->right), &(c->left), MPFI_RNDU);
    }
    else {
      inexact_left = -mpfr_const_pi (&(r->left), MPFI_RNDU);
      mpfr_neg (&(r->left), &(r->left), MPFI_RNDD);
      inexact_right = mpfr_const_pi (&(r->right), MPFI_RNDU);
    }
  }

  if (mpfr_sgn (&(r->left)) == 0) {
    /* +0 as left endpoint */
    mpfr_setsign (&(r->left), &(r->left), 0, MPFI_RNDU);
  }
  if (mpfr_sgn (&(r->right)) == 0) {
    /* -0 as right endpoint */
    mpfr_setsign (&(r->right), &(r->right), 1, MPFI_RNDD);
  }

  if (r != a) {
    mpfi_swap (a, tmp); /* same precisions */
    mpfi_clear (tmp);
  }

  if (inexact_left)
    inexact += 1;
  if (inexact_right)
    inexact += 2;

  return inexact;
}
