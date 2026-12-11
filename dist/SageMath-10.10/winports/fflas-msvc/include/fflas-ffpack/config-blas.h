/* Minimal CBLAS compatibility layer for the native Windows port.
 * BLAS is not available; all routines below are simple reference
 * implementations for float/double, sufficient for FFLAS-FFPACK/LinBox. */
#ifndef __FFLASFFPACK_config_blas_H
#define __FFLASFFPACK_config_blas_H

#include <cstddef>

#ifndef CBLAS_INT
#define CBLAS_INT int
#endif

#ifndef CBLAS_INDEX
#define CBLAS_INDEX int
#endif

enum CBLAS_ORDER { CblasRowMajor = 101, CblasColMajor = 102 };
enum CBLAS_TRANSPOSE { CblasNoTrans = 111, CblasTrans = 112, CblasConjTrans = 113 };
enum CBLAS_UPLO { CblasUpper = 121, CblasLower = 122 };
enum CBLAS_DIAG { CblasNonUnit = 131, CblasUnit = 132 };
enum CBLAS_SIDE { CblasLeft = 141, CblasRight = 142 };

extern "C" {

static inline void cblas_scopy(CBLAS_INT n, const float *x, CBLAS_INT incx, float *y, CBLAS_INT incy) {
    if (n <= 0) return;
    for (CBLAS_INT i = 0; i < n; ++i) y[i * incy] = x[i * incx];
}
static inline void cblas_dcopy(CBLAS_INT n, const double *x, CBLAS_INT incx, double *y, CBLAS_INT incy) {
    if (n <= 0) return;
    for (CBLAS_INT i = 0; i < n; ++i) y[i * incy] = x[i * incx];
}
static inline void cblas_sscal(CBLAS_INT n, float alpha, float *x, CBLAS_INT incx) {
    if (n <= 0) return;
    for (CBLAS_INT i = 0; i < n; ++i) x[i * incx] *= alpha;
}
static inline void cblas_dscal(CBLAS_INT n, double alpha, double *x, CBLAS_INT incx) {
    if (n <= 0) return;
    for (CBLAS_INT i = 0; i < n; ++i) x[i * incx] *= alpha;
}
static inline void cblas_saxpy(CBLAS_INT n, float alpha, const float *x, CBLAS_INT incx, float *y, CBLAS_INT incy) {
    if (n <= 0) return;
    for (CBLAS_INT i = 0; i < n; ++i) y[i * incy] += alpha * x[i * incx];
}
static inline void cblas_daxpy(CBLAS_INT n, double alpha, const double *x, CBLAS_INT incx, double *y, CBLAS_INT incy) {
    if (n <= 0) return;
    for (CBLAS_INT i = 0; i < n; ++i) y[i * incy] += alpha * x[i * incx];
}
static inline float cblas_sdot(CBLAS_INT n, const float *x, CBLAS_INT incx, const float *y, CBLAS_INT incy) {
    float r = 0.0f;
    for (CBLAS_INT i = 0; i < n; ++i) r += x[i * incx] * y[i * incy];
    return r;
}
static inline double cblas_ddot(CBLAS_INT n, const double *x, CBLAS_INT incx, const double *y, CBLAS_INT incy) {
    double r = 0.0;
    for (CBLAS_INT i = 0; i < n; ++i) r += x[i * incx] * y[i * incy];
    return r;
}
static inline void cblas_sgemm(CBLAS_ORDER Order, CBLAS_TRANSPOSE TransA, CBLAS_TRANSPOSE TransB,
                               CBLAS_INT m, CBLAS_INT n, CBLAS_INT k, float alpha,
                               const float *A, CBLAS_INT lda, const float *B, CBLAS_INT ldb,
                               float beta, float *C, CBLAS_INT ldc);
static inline void cblas_dgemm(CBLAS_ORDER Order, CBLAS_TRANSPOSE TransA, CBLAS_TRANSPOSE TransB,
                               CBLAS_INT m, CBLAS_INT n, CBLAS_INT k, double alpha,
                               const double *A, CBLAS_INT lda, const double *B, CBLAS_INT ldb,
                               double beta, double *C, CBLAS_INT ldc);
static inline void cblas_sgemv(CBLAS_ORDER Order, CBLAS_TRANSPOSE TransA,
                               CBLAS_INT m, CBLAS_INT n, float alpha,
                               const float *A, CBLAS_INT lda, const float *X, CBLAS_INT incX,
                               float beta, float *Y, CBLAS_INT incY);
static inline void cblas_dgemv(CBLAS_ORDER Order, CBLAS_TRANSPOSE TransA,
                               CBLAS_INT m, CBLAS_INT n, double alpha,
                               const double *A, CBLAS_INT lda, const double *X, CBLAS_INT incX,
                               double beta, double *Y, CBLAS_INT incY);
static inline void cblas_sger(CBLAS_ORDER Order, CBLAS_INT m, CBLAS_INT n,
                              float alpha, const float *X, CBLAS_INT incX,
                              const float *Y, CBLAS_INT incY, float *A, CBLAS_INT lda);
static inline void cblas_dger(CBLAS_ORDER Order, CBLAS_INT m, CBLAS_INT n,
                              double alpha, const double *X, CBLAS_INT incX,
                              const double *Y, CBLAS_INT incY, double *A, CBLAS_INT lda);
static inline void cblas_ssyrk(CBLAS_ORDER Order, CBLAS_UPLO Uplo, CBLAS_TRANSPOSE Trans,
                               CBLAS_INT n, CBLAS_INT k, float alpha, const float *A, CBLAS_INT lda,
                               float beta, float *C, CBLAS_INT ldc);
static inline void cblas_dsyrk(CBLAS_ORDER Order, CBLAS_UPLO Uplo, CBLAS_TRANSPOSE Trans,
                               CBLAS_INT n, CBLAS_INT k, double alpha, const double *A, CBLAS_INT lda,
                               double beta, double *C, CBLAS_INT ldc);

#define CBLAS_ROP(Order) ((Order) == CblasColMajor)
#define CBLAS_AIJ(Order, i, j, ld) (CBLAS_ROP(Order) ? ((i) + (j) * (ld)) : ((i) * (ld) + (j)))

static inline void cblas_sgemm(CBLAS_ORDER Order, CBLAS_TRANSPOSE TransA, CBLAS_TRANSPOSE TransB,
                               CBLAS_INT m, CBLAS_INT n, CBLAS_INT k, float alpha,
                               const float *A, CBLAS_INT lda, const float *B, CBLAS_INT ldb,
                               float beta, float *C, CBLAS_INT ldc) {
    for (CBLAS_INT i = 0; i < m; ++i)
        for (CBLAS_INT j = 0; j < n; ++j) {
            float s = 0.0f;
            for (CBLAS_INT l = 0; l < k; ++l) {
                float a = (TransA == CblasNoTrans) ? A[CBLAS_AIJ(Order, i, l, lda)] : A[CBLAS_AIJ(Order, l, i, lda)];
                float b = (TransB == CblasNoTrans) ? B[CBLAS_AIJ(Order, l, j, ldb)] : B[CBLAS_AIJ(Order, j, l, ldb)];
                s += a * b;
            }
            CBLAS_INT idx = CBLAS_AIJ(Order, i, j, ldc);
            C[idx] = alpha * s + beta * C[idx];
        }
}
static inline void cblas_dgemm(CBLAS_ORDER Order, CBLAS_TRANSPOSE TransA, CBLAS_TRANSPOSE TransB,
                               CBLAS_INT m, CBLAS_INT n, CBLAS_INT k, double alpha,
                               const double *A, CBLAS_INT lda, const double *B, CBLAS_INT ldb,
                               double beta, double *C, CBLAS_INT ldc) {
    for (CBLAS_INT i = 0; i < m; ++i)
        for (CBLAS_INT j = 0; j < n; ++j) {
            double s = 0.0;
            for (CBLAS_INT l = 0; l < k; ++l) {
                double a = (TransA == CblasNoTrans) ? A[CBLAS_AIJ(Order, i, l, lda)] : A[CBLAS_AIJ(Order, l, i, lda)];
                double b = (TransB == CblasNoTrans) ? B[CBLAS_AIJ(Order, l, j, ldb)] : B[CBLAS_AIJ(Order, j, l, ldb)];
                s += a * b;
            }
            CBLAS_INT idx = CBLAS_AIJ(Order, i, j, ldc);
            C[idx] = alpha * s + beta * C[idx];
        }
}
static inline void cblas_sgemv(CBLAS_ORDER Order, CBLAS_TRANSPOSE TransA,
                               CBLAS_INT m, CBLAS_INT n, float alpha,
                               const float *A, CBLAS_INT lda, const float *X, CBLAS_INT incX,
                               float beta, float *Y, CBLAS_INT incY) {
    CBLAS_INT len = (TransA == CblasNoTrans) ? m : n;
    for (CBLAS_INT i = 0; i < len; ++i) {
        float s = 0.0f;
        CBLAS_INT inner = (TransA == CblasNoTrans) ? n : m;
        for (CBLAS_INT j = 0; j < inner; ++j) {
            float a = (TransA == CblasNoTrans) ? A[CBLAS_AIJ(Order, i, j, lda)] : A[CBLAS_AIJ(Order, j, i, lda)];
            s += a * X[j * incX];
        }
        Y[i * incY] = alpha * s + beta * Y[i * incY];
    }
}
static inline void cblas_dgemv(CBLAS_ORDER Order, CBLAS_TRANSPOSE TransA,
                               CBLAS_INT m, CBLAS_INT n, double alpha,
                               const double *A, CBLAS_INT lda, const double *X, CBLAS_INT incX,
                               double beta, double *Y, CBLAS_INT incY) {
    CBLAS_INT len = (TransA == CblasNoTrans) ? m : n;
    for (CBLAS_INT i = 0; i < len; ++i) {
        double s = 0.0;
        CBLAS_INT inner = (TransA == CblasNoTrans) ? n : m;
        for (CBLAS_INT j = 0; j < inner; ++j) {
            double a = (TransA == CblasNoTrans) ? A[CBLAS_AIJ(Order, i, j, lda)] : A[CBLAS_AIJ(Order, j, i, lda)];
            s += a * X[j * incX];
        }
        Y[i * incY] = alpha * s + beta * Y[i * incY];
    }
}
static inline void cblas_sger(CBLAS_ORDER Order, CBLAS_INT m, CBLAS_INT n,
                              float alpha, const float *X, CBLAS_INT incX,
                              const float *Y, CBLAS_INT incY, float *A, CBLAS_INT lda) {
    for (CBLAS_INT i = 0; i < m; ++i)
        for (CBLAS_INT j = 0; j < n; ++j)
            A[CBLAS_AIJ(Order, i, j, lda)] += alpha * X[i * incX] * Y[j * incY];
}
static inline void cblas_dger(CBLAS_ORDER Order, CBLAS_INT m, CBLAS_INT n,
                              double alpha, const double *X, CBLAS_INT incX,
                              const double *Y, CBLAS_INT incY, double *A, CBLAS_INT lda) {
    for (CBLAS_INT i = 0; i < m; ++i)
        for (CBLAS_INT j = 0; j < n; ++j)
            A[CBLAS_AIJ(Order, i, j, lda)] += alpha * X[i * incX] * Y[j * incY];
}
static inline void cblas_ssyrk(CBLAS_ORDER Order, CBLAS_UPLO Uplo, CBLAS_TRANSPOSE Trans,
                               CBLAS_INT n, CBLAS_INT k, float alpha, const float *A, CBLAS_INT lda,
                               float beta, float *C, CBLAS_INT ldc) {
    for (CBLAS_INT i = 0; i < n; ++i)
        for (CBLAS_INT j = 0; j < n; ++j) {
            if ((Uplo == CblasUpper && i > j) || (Uplo == CblasLower && i < j)) continue;
            float s = 0.0f;
            for (CBLAS_INT l = 0; l < k; ++l) {
                float a = (Trans == CblasNoTrans) ? A[CBLAS_AIJ(Order, i, l, lda)] : A[CBLAS_AIJ(Order, l, i, lda)];
                float b = (Trans == CblasNoTrans) ? A[CBLAS_AIJ(Order, j, l, lda)] : A[CBLAS_AIJ(Order, l, j, lda)];
                s += a * b;
            }
            CBLAS_INT idx = CBLAS_AIJ(Order, i, j, ldc);
            C[idx] = alpha * s + beta * C[idx];
        }
}
static inline void cblas_dsyrk(CBLAS_ORDER Order, CBLAS_UPLO Uplo, CBLAS_TRANSPOSE Trans,
                               CBLAS_INT n, CBLAS_INT k, double alpha, const double *A, CBLAS_INT lda,
                               double beta, double *C, CBLAS_INT ldc) {
    for (CBLAS_INT i = 0; i < n; ++i)
        for (CBLAS_INT j = 0; j < n; ++j) {
            if ((Uplo == CblasUpper && i > j) || (Uplo == CblasLower && i < j)) continue;
            double s = 0.0;
            for (CBLAS_INT l = 0; l < k; ++l) {
                double a = (Trans == CblasNoTrans) ? A[CBLAS_AIJ(Order, i, l, lda)] : A[CBLAS_AIJ(Order, l, i, lda)];
                double b = (Trans == CblasNoTrans) ? A[CBLAS_AIJ(Order, j, l, lda)] : A[CBLAS_AIJ(Order, l, j, lda)];
                s += a * b;
            }
            CBLAS_INT idx = CBLAS_AIJ(Order, i, j, ldc);
            C[idx] = alpha * s + beta * C[idx];
        }
}

#define cblas_imptrsm cblas_dtrsm_not_implemented


static inline void cblas_strsm(CBLAS_ORDER Order, CBLAS_SIDE Side, CBLAS_UPLO Uplo,
                               CBLAS_TRANSPOSE TransA, CBLAS_DIAG Diag,
                               CBLAS_INT m, CBLAS_INT n, float alpha,
                               const float *A, CBLAS_INT lda, float *B, CBLAS_INT ldb) {
    int left = (Side == CblasLeft);
    CBLAS_INT rows = left ? m : n;
    CBLAS_INT cols = left ? n : m;
    for (CBLAS_INT c = 0; c < cols; ++c) {
        for (CBLAS_INT r = 0; r < rows; ++r) {
            float s = alpha * B[CBLAS_AIJ(Order, left ? r : c, left ? c : r, ldb)];
            CBLAS_INT step = (TransA == CblasNoTrans) ? 1 : -1;
            CBLAS_INT start = (TransA == CblasNoTrans) ? (left ? r : c) : (left ? rows - 1 - r : cols - 1 - c);
            CBLAS_INT i0 = left ? 0 : 0;
            if (left) {
                if (TransA == CblasNoTrans) {
                    if (Uplo == CblasUpper) {
                        for (CBLAS_INT k = r + 1; k < rows; ++k) s -= A[CBLAS_AIJ(Order, r, k, lda)] * B[CBLAS_AIJ(Order, k, c, ldb)];
                    } else {
                        for (CBLAS_INT k = 0; k < r; ++k) s -= A[CBLAS_AIJ(Order, r, k, lda)] * B[CBLAS_AIJ(Order, k, c, ldb)];
                    }
                } else {
                    if (Uplo == CblasUpper) {
                        for (CBLAS_INT k = r + 1; k < rows; ++k) s -= A[CBLAS_AIJ(Order, k, r, lda)] * B[CBLAS_AIJ(Order, k, c, ldb)];
                    } else {
                        for (CBLAS_INT k = 0; k < r; ++k) s -= A[CBLAS_AIJ(Order, k, r, lda)] * B[CBLAS_AIJ(Order, k, c, ldb)];
                    }
                }
                if (Diag == CblasNonUnit) s /= A[CBLAS_AIJ(Order, r, r, lda)];
                B[CBLAS_AIJ(Order, r, c, ldb)] = s;
            } else {
                if (TransA == CblasNoTrans) {
                    if (Uplo == CblasUpper) {
                        for (CBLAS_INT k = c + 1; k < cols; ++k) s -= B[CBLAS_AIJ(Order, r, k, ldb)] * A[CBLAS_AIJ(Order, k, c, lda)];
                    } else {
                        for (CBLAS_INT k = 0; k < c; ++k) s -= B[CBLAS_AIJ(Order, r, k, ldb)] * A[CBLAS_AIJ(Order, k, c, lda)];
                    }
                } else {
                    if (Uplo == CblasUpper) {
                        for (CBLAS_INT k = c + 1; k < cols; ++k) s -= B[CBLAS_AIJ(Order, r, k, ldb)] * A[CBLAS_AIJ(Order, c, k, lda)];
                    } else {
                        for (CBLAS_INT k = 0; k < c; ++k) s -= B[CBLAS_AIJ(Order, r, k, ldb)] * A[CBLAS_AIJ(Order, c, k, lda)];
                    }
                }
                if (Diag == CblasNonUnit) s /= A[CBLAS_AIJ(Order, c, c, lda)];
                B[CBLAS_AIJ(Order, r, c, ldb)] = s;
            }
        }
    }
}
static inline void cblas_dtrsm(CBLAS_ORDER Order, CBLAS_SIDE Side, CBLAS_UPLO Uplo,
                               CBLAS_TRANSPOSE TransA, CBLAS_DIAG Diag,
                               CBLAS_INT m, CBLAS_INT n, double alpha,
                               const double *A, CBLAS_INT lda, double *B, CBLAS_INT ldb) {
    int left = (Side == CblasLeft);
    CBLAS_INT rows = left ? m : n;
    CBLAS_INT cols = left ? n : m;
    for (CBLAS_INT c = 0; c < cols; ++c) {
        for (CBLAS_INT r = 0; r < rows; ++r) {
            double s = alpha * B[CBLAS_AIJ(Order, left ? r : c, left ? c : r, ldb)];
            if (left) {
                if (TransA == CblasNoTrans) {
                    if (Uplo == CblasUpper) {
                        for (CBLAS_INT k = r + 1; k < rows; ++k) s -= A[CBLAS_AIJ(Order, r, k, lda)] * B[CBLAS_AIJ(Order, k, c, ldb)];
                    } else {
                        for (CBLAS_INT k = 0; k < r; ++k) s -= A[CBLAS_AIJ(Order, r, k, lda)] * B[CBLAS_AIJ(Order, k, c, ldb)];
                    }
                } else {
                    if (Uplo == CblasUpper) {
                        for (CBLAS_INT k = r + 1; k < rows; ++k) s -= A[CBLAS_AIJ(Order, k, r, lda)] * B[CBLAS_AIJ(Order, k, c, ldb)];
                    } else {
                        for (CBLAS_INT k = 0; k < r; ++k) s -= A[CBLAS_AIJ(Order, k, r, lda)] * B[CBLAS_AIJ(Order, k, c, ldb)];
                    }
                }
                if (Diag == CblasNonUnit) s /= A[CBLAS_AIJ(Order, r, r, lda)];
                B[CBLAS_AIJ(Order, r, c, ldb)] = s;
            } else {
                if (TransA == CblasNoTrans) {
                    if (Uplo == CblasUpper) {
                        for (CBLAS_INT k = c + 1; k < cols; ++k) s -= B[CBLAS_AIJ(Order, r, k, ldb)] * A[CBLAS_AIJ(Order, k, c, lda)];
                    } else {
                        for (CBLAS_INT k = 0; k < c; ++k) s -= B[CBLAS_AIJ(Order, r, k, ldb)] * A[CBLAS_AIJ(Order, k, c, lda)];
                    }
                } else {
                    if (Uplo == CblasUpper) {
                        for (CBLAS_INT k = c + 1; k < cols; ++k) s -= B[CBLAS_AIJ(Order, r, k, ldb)] * A[CBLAS_AIJ(Order, c, k, lda)];
                    } else {
                        for (CBLAS_INT k = 0; k < c; ++k) s -= B[CBLAS_AIJ(Order, r, k, ldb)] * A[CBLAS_AIJ(Order, c, k, lda)];
                    }
                }
                if (Diag == CblasNonUnit) s /= A[CBLAS_AIJ(Order, c, c, lda)];
                B[CBLAS_AIJ(Order, r, c, ldb)] = s;
            }
        }
    }
}


static inline void cblas_strmm(CBLAS_ORDER Order, CBLAS_SIDE Side, CBLAS_UPLO Uplo,
                               CBLAS_TRANSPOSE TransA, CBLAS_DIAG Diag,
                               CBLAS_INT m, CBLAS_INT n, float alpha,
                               const float *A, CBLAS_INT lda, float *B, CBLAS_INT ldb) {
    int left = (Side == CblasLeft);
    float *tmp = (float *)malloc(sizeof(float) * (size_t)m * (size_t)n);
    if (!tmp) return;
    for (CBLAS_INT i = 0; i < m; ++i)
        for (CBLAS_INT j = 0; j < n; ++j) {
            float s = 0.0f;
            if (left) {
                for (CBLAS_INT k = 0; k < m; ++k) {
                    int in_tri = (Uplo == CblasUpper) ? (k >= i) : (k <= i);
                    if (!in_tri) continue;
                    if (Diag == CblasUnit && k == i) continue;
                    float a = (TransA == CblasNoTrans) ? A[CBLAS_AIJ(Order, i, k, lda)] : A[CBLAS_AIJ(Order, k, i, lda)];
                    s += a * B[CBLAS_AIJ(Order, k, j, ldb)];
                }
            } else {
                for (CBLAS_INT k = 0; k < n; ++k) {
                    int in_tri = (Uplo == CblasUpper) ? (k >= j) : (k <= j);
                    if (!in_tri) continue;
                    if (Diag == CblasUnit && k == j) continue;
                    float a = (TransA == CblasNoTrans) ? A[CBLAS_AIJ(Order, k, j, lda)] : A[CBLAS_AIJ(Order, j, k, lda)];
                    s += B[CBLAS_AIJ(Order, i, k, ldb)] * a;
                }
            }
            if (Diag == CblasUnit) {
                if (left) s += B[CBLAS_AIJ(Order, i, j, ldb)];
                else s += B[CBLAS_AIJ(Order, i, j, ldb)];
            }
            tmp[(size_t)i * n + j] = alpha * s;
        }
    for (CBLAS_INT i = 0; i < m; ++i)
        for (CBLAS_INT j = 0; j < n; ++j)
            B[CBLAS_AIJ(Order, i, j, ldb)] = tmp[(size_t)i * n + j];
    free(tmp);
}
static inline void cblas_dtrmm(CBLAS_ORDER Order, CBLAS_SIDE Side, CBLAS_UPLO Uplo,
                               CBLAS_TRANSPOSE TransA, CBLAS_DIAG Diag,
                               CBLAS_INT m, CBLAS_INT n, double alpha,
                               const double *A, CBLAS_INT lda, double *B, CBLAS_INT ldb) {
    int left = (Side == CblasLeft);
    double *tmp = (double *)malloc(sizeof(double) * (size_t)m * (size_t)n);
    if (!tmp) return;
    for (CBLAS_INT i = 0; i < m; ++i)
        for (CBLAS_INT j = 0; j < n; ++j) {
            double s = 0.0;
            if (left) {
                for (CBLAS_INT k = 0; k < m; ++k) {
                    int in_tri = (Uplo == CblasUpper) ? (k >= i) : (k <= i);
                    if (!in_tri) continue;
                    if (Diag == CblasUnit && k == i) continue;
                    double a = (TransA == CblasNoTrans) ? A[CBLAS_AIJ(Order, i, k, lda)] : A[CBLAS_AIJ(Order, k, i, lda)];
                    s += a * B[CBLAS_AIJ(Order, k, j, ldb)];
                }
            } else {
                for (CBLAS_INT k = 0; k < n; ++k) {
                    int in_tri = (Uplo == CblasUpper) ? (k >= j) : (k <= j);
                    if (!in_tri) continue;
                    if (Diag == CblasUnit && k == j) continue;
                    double a = (TransA == CblasNoTrans) ? A[CBLAS_AIJ(Order, k, j, lda)] : A[CBLAS_AIJ(Order, j, k, lda)];
                    s += B[CBLAS_AIJ(Order, i, k, ldb)] * a;
                }
            }
            if (Diag == CblasUnit) s += B[CBLAS_AIJ(Order, i, j, ldb)];
            tmp[(size_t)i * n + j] = alpha * s;
        }
    for (CBLAS_INT i = 0; i < m; ++i)
        for (CBLAS_INT j = 0; j < n; ++j)
            B[CBLAS_AIJ(Order, i, j, ldb)] = tmp[(size_t)i * n + j];
    free(tmp);
}

} /* extern "C" */

#endif
