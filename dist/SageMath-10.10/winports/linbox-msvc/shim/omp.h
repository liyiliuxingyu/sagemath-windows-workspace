/* Minimal OpenMP stub for the native Windows port (no OpenMP).
 * LinBox/FFLAS headers reference omp.h even when OpenMP is disabled. */
#ifndef OMP_STUB_H
#define OMP_STUB_H
#ifdef __cplusplus
extern "C" {
#endif
static inline int omp_get_max_threads(void) { return 1; }
static inline int omp_get_num_threads(void) { return 1; }
static inline int omp_get_thread_num(void) { return 0; }
static inline int omp_in_parallel(void) { return 0; }
static inline void omp_set_num_threads(int n) { (void)n; }
static inline void omp_set_dynamic(int n) { (void)n; }
static inline int omp_get_dynamic(void) { return 0; }
static inline double omp_get_wtime(void) { return 0.0; }
static inline double omp_get_wtick(void) { return 1.0; }
static inline void omp_init_lock(void *l) { (void)l; }
static inline void omp_destroy_lock(void *l) { (void)l; }
static inline void omp_set_lock(void *l) { (void)l; }
static inline void omp_unset_lock(void *l) { (void)l; }
static inline int omp_test_lock(void *l) { (void)l; return 1; }
#ifdef __cplusplus
}
#endif
#endif
