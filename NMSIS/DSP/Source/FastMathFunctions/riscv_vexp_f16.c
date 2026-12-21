/* ----------------------------------------------------------------------
 * Project:      NMSIS DSP Library
 * Title:        riscv_vlog_f16.c
 * Description:  Fast vectorized log
 *
 * $Date:        23 April 2021
 * $Revision:    V1.9.0
 *
 * Target Processor: RISC-V Cores
 * -------------------------------------------------------------------- */

/*
 * Copyright (C) 2010-2021 ARM Limited or its affiliates. All rights reserved.
 * Copyright (c) 2019 Nuclei Limited. All rights reserved.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the License); you may
 * not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an AS IS BASIS, WITHOUT
 * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */


#include "dsp/fast_math_functions_f16.h"

#if defined(RISCV_FLOAT16_SUPPORTED)

#include "riscv_common_tables.h"

#if defined(RISCV_MATH_VECTOR_ZVFH)
#include "riscv_vec_math_f16.h"
#endif /* defined(RISCV_MATH_VECTOR_ZVFH) */

/**
  @addtogroup vexp
  @{
 */

/**
  @brief         Floating-point vector of exp values.
  @param[in]     pSrc       points to the input vector
  @param[out]    pDst       points to the output vector
  @param[in]     blockSize  number of samples in each vector
 */
RISCV_DSP_ATTRIBUTE void riscv_vexp_f16(
  const float16_t * pSrc,
        float16_t * pDst,
        uint32_t blockSize)
{
   uint32_t blkCnt;

#if defined(RISCV_MATH_VECTOR_ZVFH)
   size_t l;
   blkCnt = blockSize;
   vfloat16m8_t vx, vy;
   for (; (l = __riscv_vsetvl_e16m8(blkCnt)) > 0; blkCnt -= l) {
     vx = __riscv_vle16_v_f16m8(pSrc, l);
     vbool2_t outside = __riscv_vmor_mm_b2(
         __riscv_vmfgt_vf_f16m8_b2(vx, (float16_t)c_exp_hi_f16, l),
         __riscv_vmflt_vf_f16m8_b2(vx, (float16_t)c_exp_lo_f16, l), l);
     outside = __riscv_vmor_mm_b2(
         outside, __riscv_vmfne_vv_f16m8_b2(vx, vx, l), l);
     if (__riscv_vcpop_m_b2(outside, l)) {
       for (size_t i = 0; i < l; ++i)
         pDst[i] = (float16_t)expf((float32_t)pSrc[i]);
     } else {
       vy = exp_ps_f16_m8(vx, l);
       __riscv_vse16_v_f16m8(pDst, vy, l);
     }
     pSrc += l;
     pDst += l;
   }
#else
   blkCnt = blockSize;

   while (blkCnt > 0U)
   {
      /* C = log(A) */
  
      /* Calculate log and store result in destination buffer. */
      *pDst++ = (_Float16)expf((float32_t)*pSrc++);
  
      /* Decrement loop counter */
      blkCnt--;
   }
#endif /* defined(RISCV_MATH_VECTOR_ZVFH) */
}

#endif /* #if defined(RISCV_FLOAT16_SUPPORTED) */ 

/**
  @} end of vexp group
 */
