r"""
FLINT-backed replacements for the LinBox interface functions.

This is the local native-Windows port: LinBox/Givaro/FFLAS have no MSVC
build, but all five operations used by Sage (matrix product, characteristic
polynomial, minimal polynomial, rank, determinant) are available in FLINT's
fmpz_mat module, so the C interface is reimplemented with FLINT.
"""
# ****************************************************************************
#       Copyright (C) 2007 Martin Albrecht
#       Copyright (C) 2008 Clement Pernet
#       Copyright (C) 2017-2018 Vincent Delecroix
#
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 2 of the License, or
# (at your option) any later version.
#                  https://www.gnu.org/licenses/
# ****************************************************************************

from sage.libs.flint.types cimport fmpz_t, fmpz_mat_t, fmpz_poly_t
from sage.libs.flint.fmpz_mat cimport (fmpz_mat_mul, fmpz_mat_charpoly,
    fmpz_mat_minpoly, fmpz_mat_rank, fmpz_mat_det)


cdef void linbox_fmpz_mat_mul(fmpz_mat_t C, fmpz_mat_t A, fmpz_mat_t B) noexcept:
    fmpz_mat_mul(C, A, B)


cdef void linbox_fmpz_mat_charpoly(fmpz_poly_t cp, fmpz_mat_t A) noexcept:
    fmpz_mat_charpoly(cp, A)


cdef void linbox_fmpz_mat_minpoly(fmpz_poly_t mp, fmpz_mat_t A) noexcept:
    fmpz_mat_minpoly(mp, A)


cdef size_t linbox_fmpz_mat_rank(fmpz_mat_t A) noexcept:
    return <size_t> fmpz_mat_rank(A)


cdef void linbox_fmpz_mat_det(fmpz_t det, fmpz_mat_t A) noexcept:
    fmpz_mat_det(det, A)
