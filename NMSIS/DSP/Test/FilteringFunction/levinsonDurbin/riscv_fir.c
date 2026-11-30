//
// Created by lujun on 19-6-28.
//
// This contains IIR, iir and lms filters
// each one has it's own function.
// All function can be found in main function.
// If you don't want to use it, then comment it.
//
// This part only tests result after 50 dots.If you want to test results' all
// dots, please define  WITH_FRONT
//
// If there are too much numbers which makes it hard to read,in VScode you can
// press alt and z can shrimp them to one line
//
// You MUST be careful about overflow.
#include "riscv_math.h"
#include <stdint.h>
#include "../common.h"

#include "../HelperFunctions/math_helper.c"
#include "../HelperFunctions/ref_helper.c"

#include <stdio.h>
#include <math.h>

int test_flag_error = 0;

BENCH_DECLARE_VAR();

/* ==== Minimal helper: generate positive-definite Toeplitz phi ===========
 * phi[k] = sum_{i=1..M} c_i * r_i^{|k|} * cos(w_i * k)
 * c_i > 0, r_i in (0.85, 0.98), w_i in (0.05, pi/4], plus diagonal loading.
 * Output is scaled to a q31-safe range: phi[0] <= INT32_MAX/2.
 */
#define PHI_MAX_LEN 256
#define PHI_M_KERNEL 4

static void generate_phi_f32(float32_t *phi, int P)
{
    double c[PHI_M_KERNEL], r[PHI_M_KERNEL], w[PHI_M_KERNEL];
    double phi_d[PHI_MAX_LEN];
    double maxv = 0.0, scale;

    for (int i = 0; i < PHI_M_KERNEL; i++) {
        c[i] = 0.5 + 0.5 * ((double)rand() / RAND_MAX);
        r[i] = 0.85 + 0.13 * ((double)rand() / RAND_MAX);
        w[i] = 0.05 + (M_PI / 4.0 - 0.05) * ((double)rand() / RAND_MAX);
    }

    for (int k = 0; k <= P; k++) {
        double s = 0.0;
        for (int i = 0; i < PHI_M_KERNEL; i++) {
            s += c[i] * pow(r[i], (double)k) * cos(w[i] * (double)k);
        }
        phi_d[k] = s;
    }

    phi_d[0] += 1e-3 * phi_d[0]; /* diagonal loading */

    for (int k = 0; k <= P; k++) {
        double v = fabs(phi_d[k]);
        if (v > maxv) maxv = v;
    }
    scale = 0.5 / maxv;
    scale = fmin(scale, 0.5 / phi_d[0]);

    for (int k = 0; k <= P; k++) {
        phi[k] = (float32_t)(phi_d[k] * scale);
    }
}

#if defined (RISCV_FLOAT16_SUPPORTED)
static void generate_phi_f16(float16_t *phi, int P)
{
    double c[PHI_M_KERNEL], r[PHI_M_KERNEL], w[PHI_M_KERNEL];
    double phi_d[PHI_MAX_LEN];
    double maxv = 0.0, scale;

    for (int i = 0; i < PHI_M_KERNEL; i++) {
        c[i] = 0.5 + 0.5 * ((double)rand() / RAND_MAX);
        r[i] = 0.85 + 0.13 * ((double)rand() / RAND_MAX);
        w[i] = 0.05 + (M_PI / 4.0 - 0.05) * ((double)rand() / RAND_MAX);
    }

    for (int k = 0; k <= P; k++) {
        double s = 0.0;
        for (int i = 0; i < PHI_M_KERNEL; i++) {
            s += c[i] * pow(r[i], (double)k) * cos(w[i] * (double)k);
        }
        phi_d[k] = s;
    }

    phi_d[0] += 1e-3 * phi_d[0]; /* diagonal loading */

    for (int k = 0; k <= P; k++) {
        double v = fabs(phi_d[k]);
        if (v > maxv) maxv = v;
    }
    scale = 0.5 / maxv;
    scale = fmin(scale, 0.5 / phi_d[0]);

    for (int k = 0; k <= P; k++) {
        phi[k] = (float16_t)(phi_d[k] * scale);
    }
}
#endif

static void generate_phi_q31(q31_t *phi, int P)
{
    double c[PHI_M_KERNEL], r[PHI_M_KERNEL], w[PHI_M_KERNEL];
    double phi_d[PHI_MAX_LEN];
    double maxv = 0.0, scale;

    for (int i = 0; i < PHI_M_KERNEL; i++) {
        c[i] = 0.5 + 0.5 * ((double)rand() / RAND_MAX);
        r[i] = 0.85 + 0.13 * ((double)rand() / RAND_MAX);
        w[i] = 0.05 + (M_PI / 4.0 - 0.05) * ((double)rand() / RAND_MAX);
    }

    for (int k = 0; k <= P; k++) {
        double s = 0.0;
        for (int i = 0; i < PHI_M_KERNEL; i++) {
            s += c[i] * pow(r[i], (double)k) * cos(w[i] * (double)k);
        }
        phi_d[k] = s;
    }

    phi_d[0] += 1e-3 * phi_d[0]; /* diagonal loading */

    for (int k = 0; k <= P; k++) {
        double v = fabs(phi_d[k]);
        if (v > maxv) maxv = v;
    }
    scale = 0.5 * (double)INT32_MAX / maxv;
    scale = fmin(scale, 0.5 * (double)INT32_MAX / phi_d[0]);

    for (int k = 0; k <= P; k++) {
        double v = phi_d[k] * scale;
        if (v > (double)INT32_MAX - 1) v = (double)INT32_MAX - 1;
        if (v < (double)INT32_MIN + 1) v = (double)INT32_MIN + 1;
        phi[k] = (q31_t)llround(v);
    }
}

//***************************************************************************************
//				iir		Lattice Filters
//***************************************************************************************
static void DSP_levinson_durbin_f32(void)
{
    int nbCoefs = 180;
    float32_t phi[256];
    float32_t a[256], a_ref[256];
    float32_t err, err_ref;
    generate_phi_f32(phi, nbCoefs);
    BENCH_START(riscv_levinson_durbin_f32);
    riscv_levinson_durbin_f32(phi, a, &err, nbCoefs);
    BENCH_END(riscv_levinson_durbin_f32);
    ref_levinson_durbin_f32(phi, a_ref, &err_ref, nbCoefs);
    // ScaleV alue = 0.052219514664161221f * 0.04279801741658381f;
    for(int i = 0; i < nbCoefs; i++) {
        if (fabs(a_ref[i] - a[i]) > DELTAF32) {
            BENCH_ERROR(riscv_levinson_durbin_f32);
            printf("evinson_durbin a failed, index: %d, expect: %f, actual: %f\n", i, a_ref[i], a[i]);
            test_flag_error = 1;
        }
    }

    if (fabs(err_ref - err) > DELTAF32) {
        BENCH_ERROR(riscv_levinson_durbin_f32);
        printf("evinson_durbin err failed, expect: %f, actual: %f\n", err_ref, err);
        test_flag_error = 1;
    }
    BENCH_STATUS(riscv_levinson_durbin_f32);
}

#if defined (RISCV_FLOAT16_SUPPORTED)
static void DSP_levinson_durbin_f16(void)
{
    int nbCoefs = 180;
    float16_t phi[256];
    float16_t a[256], a_ref[256];
    float16_t err, err_ref;
    generate_phi_f16(phi, nbCoefs);
    BENCH_START(riscv_levinson_durbin_f16);
    riscv_levinson_durbin_f16(phi, a, &err, nbCoefs);
    BENCH_END(riscv_levinson_durbin_f16);
    ref_levinson_durbin_f16(phi, a_ref, &err_ref, nbCoefs);
    for(int i = 0; i < nbCoefs; i++) {
        if (fabs((float32_t)a_ref[i] - (float32_t)a[i]) > DELTAF32) {
            BENCH_ERROR(riscv_levinson_durbin_f16);
            printf("evinson_durbin a failed, index: %d, expect: %f, actual: %f\n", i, (float32_t)a_ref[i], (float32_t)a[i]);
            test_flag_error = 1;
        }
    }
    if (fabs((float32_t)err_ref - (float32_t)err) > DELTAF32) {
        BENCH_ERROR(riscv_levinson_durbin_f16);
        printf("evinson_durbin err failed, expect: %f, actual: %f\n", (float32_t)err_ref, (float32_t)err);
        test_flag_error = 1;
    }
    BENCH_STATUS(riscv_levinson_durbin_f16);
}
#endif /* defined (RISCV_FLOAT16_SUPPORTED) */

static void DSP_levinson_durbin_q31(void)
{
    int nbCoefs = 180;
    q31_t phi[256];
    q31_t a[256] = {0}, a_ref[256] = {0};
    q31_t err = 0, err_ref = 0;
    generate_phi_q31(phi, nbCoefs);
    BENCH_START(riscv_levinson_durbin_q31);
    riscv_levinson_durbin_q31(phi, a, &err, nbCoefs);
    BENCH_END(riscv_levinson_durbin_q31);
    ref_levinson_durbin_q31(phi, a_ref, &err_ref, nbCoefs);
    // ScaleValue = 0.052219514664161221f * 0.04279801741658381f;
    for(int i = 0;i < nbCoefs; i++)
        if (a_ref[i] != a[i]) {
            BENCH_ERROR(riscv_levinson_durbin_q31);
            printf("evinson_durbin a failed, index: %d, expect: %d, actual: %d\n", i, a_ref[i], a[i]);
            test_flag_error = 1;
        }
    if (err_ref != err) {
        BENCH_ERROR(riscv_levinson_durbin_q31);
        printf("evinson_durbin err failed, expect: %x, actual: %x\n", err_ref, err);
        test_flag_error = 1;
    }
    BENCH_STATUS(riscv_levinson_durbin_q31);
}

int main(void)
{
    BENCH_INIT();
    DSP_levinson_durbin_f32();
    DSP_levinson_durbin_q31();
#if defined (RISCV_FLOAT16_SUPPORTED)
    DSP_levinson_durbin_f16();
#endif /* defined (RISCV_FLOAT16_SUPPORTED) */

    if (test_flag_error) {
        printf("test error apprears, please recheck.\n");
        return 1;
    } else {
        printf("all test are passed. Well done!\n");
    }
    return 0;
}
