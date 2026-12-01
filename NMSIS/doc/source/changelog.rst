.. _changelog:

Changelog
=========

V1.7.0-dev
----------

This is the version of ``V1.7.0`` release, still in development.

* **NMSIS-Core**

  - Introduce ``CFG_SOC_CLUSTERID_OFS`` (default 8) and ``CFG_SOC_LOCAL_HARTID_MASK`` macros to
    configure the cluster id / local hart id bit-field split in the ``mhartid``/``shartid`` CSR,
    replacing the hardcoded bit 8 / 0xFF assumptions in ``core_feature_base.h``

    - These macros should be defined in the SoC feature header ``socfeature.h``, which is
      included **before** ``nmsis_core.h`` (normally via ``<Device>.h``); if not defined there,
      the default fallback values are used
  - Clarify the semantics of the hart related APIs in ``core_feature_base.h``: full hart id
    (``__get_hart_id``), cluster id (``__get_cluster_id``), local hart id (``__get_local_hart_id``,
    new), and hart index (``__get_hart_index``, the value used to address per-hart resources);

    - Add new ``__get_local_hart_id()`` / ``__get_local_hart_id_s()`` APIs
    - Update ``__get_cluster_id()`` / ``__get_cluster_id_s()`` to use ``CFG_SOC_CLUSTERID_OFS``
    - Update ``__get_hart_index()`` / ``__get_hart_index_s()`` to mask the local hart id with
      ``CFG_SOC_LOCAL_HARTID_MASK`` before applying ``__HARTID_OFFSET``

  - Update ``core_feature_plic.h``, ``core_feature_timer.h``, ``core_feature_cidu.h`` and
    ``core_feature_smpcc.h`` documentation to clarify that per-hart resources (PLIC context ID,
    system timer MSIP/compare registers, CIDU ``core_id``, SMPCC ``client_id``) are addressed by
    the hart index instead of the full hart id
  - Clear the SSIP bit in the ``sip`` CSR in ``SysTimer_ClearHartSWIRQ_S`` so the supervisor mode
    software interrupt can also be cleared in PLIC interrupt mode (a no-op in ECLIC mode)
  - Add ``MTLB_CTL_ECC_EN``/``MTLB_CTL_ECC_EXCP_EN``/``MTLB_CTL_ECC_CHK_EN`` macros and Nuclei
    custom core interrupt numbers (``IRQ_CCICI`` 16, ``IRQ_CCERR`` 17, ``IRQ_BWEI`` 18) in
    ``riscv_encoding.h``
  - Add new HPM event macros (``EVENT_TYPE_1_ICACHE_PREFETCH_MISS`` and VPU instruction commit
    events for event type 2) and remove the duplicated ``EVENT_TYPE_3_ICACHE_PREFETCH_MISS``
    define in ``nmsis_bench.h``
  - Fix ``CSR_DILM_CTL_Type`` typo to ``CSR_MDLM_CTL_Type`` in ``core_feature_base.h``
  - Fix ``_reserved`` bit width of ``ECC_ERR_MSK_Type`` (29 to 30) in ``core_feature_smpcc.h``
  - Remove unused variable in ``CIDU_ResetFirstClaimMode`` in ``core_feature_cidu.h``
  - Add ``IINFO_EnableCCShort()`` and ``IINFO_DisableCCShort()`` APIs in ``core_feature_iinfo.h``
    to enable or disable cluster cache short access.
  - Add Smrnmi/Smdbltrp (resumable NMI and double trap) support: the ``CSR_MNSCRATCH``, ``CSR_MNEPC``,
    ``CSR_MNCAUSE`` and ``CSR_MNSTATUS`` CSRs, the ``MSTATUS_MDT``/``MSTATUSH_MDT``/``SSTATUS_SDT`` status bits,
    the ``MENVCFG_DTE``/``MENVCFGH_DTE`` bits and the ``mmisc_ctl.rnmi_dbtr_en`` bit in ``riscv_encoding.h``,
    plus the matching accessors and the ``CSR_MNSTATUS_Type``/``CSR_MNCAUSE_Type`` unions in ``core_feature_base.h``
  - Move ``__get_nmi_entry()``/``__set_nmi_entry()`` from ``core_feature_eclic.h`` to ``core_feature_base.h``:
    they only access ``CSR_MNVEC`` and are not an ECLIC feature, so a core without ECLIC can use them as well
  - Extend the ``isa_support1`` IINFO field in ``core_feature_iinfo.h`` with ``rva23``, ``zibi``, ``zfinx``,
    ``zdinx``, ``zhinx``, ``zba_zbb_zbs`` and ``zbc``, and add the ``IINFO_IsSmrnmiSupported()``/
    ``IINFO_IsSmdbltrpSupported()``/``IINFO_IsSsdbltrpSupported()`` probes

* **NMSIS-DSP**

  - Fix incorrect RVV results in ``riscv_conv_partial_f32`` by using the tail-undisturbed (``tu``) policy.
  - Fix DCT4 test state buffer sizes to prevent out-of-bounds RFFT output writes.
  - Fix FilteringFunctions benchmark coefficient fills to stay within ``NUM_TAPS`` buffers.
  - Fix fast Q15 reference tests to match library saturation and truncation arithmetic.

* **Documentation**

  - Clarify the four hart related concepts (full hart id, cluster id, local hart id and hart index)
    and the ``CFG_SOC_CLUSTERID_OFS``/``CFG_SOC_LOCAL_HARTID_MASK`` configuration of the SoC feature
    header ``socfeature.h``
  - Document the Nuclei custom core interrupt numbers 16/17/18 (``CCICI``/``CCERR``/``BWEI``) and update the
    interrupt allocation example
  - Add the NMI/RNMI and double trap section (``CSR_MNVEC`` entry selection via ``CSR_MMISC_CTL[9]``, the RNMI
    CSRs, the ``MDT``/``SDT``/``DTE`` status bits, the ``RNMI_Init()`` setup sequence and the double trap cause)
    and a new IINFO API page
  - Emit the IINFO doxygen groups by defining ``__IINFO_BASEADDR`` in the doxygen config, and follow the
    IREGION layout for the IINFO/ECLIC/TIMER base addresses
  - Group the NMI/RNMI entry accessors under the ``NMSIS_Core_IntExc`` doxygen group, so they are
    documented on the interrupts and exceptions page

* **CI**

  - Upgrade the GitHub actions of the documentation workflow to the Node.js 24 releases
    (``actions/checkout@v7`` and ``actions/upload-artifact@v7``)

V1.6.0
------

This is the version of ``V1.6.0`` release.

.. important::

   - **Breaking Change**: The 32-bit AMO intrinsic APIs in ``core_feature_base.h`` (``__AMOADD_W``, ``__AMOAND_W``,
     ``__AMOOR_W``, ``__AMOXOR_W``, ``__AMOMAXU_W``, ``__AMOMAX_W``, ``__AMOMINU_W``, ``__AMOMIN_W``,
     ``__AMOSWAP_W``, ``__CAS_W``) have been completely reimplemented. The previous implementation had concurrency
     issues (returning memory value instead of the result register) and incorrect instruction suffixes (``.d`` instead
     of ``.w``), which did not conform to the RISC-V intrinsic API semantics. The new implementation fixes all of
     these issues. Users relying on the old behavior should review and update their code accordingly.
   - **Breaking Change**: The ``RISCV_MATH_VECTOR_FLOAT16`` macro in ``riscv_math_types_f16.h`` has been
     renamed to ``RISCV_MATH_VECTOR_ZVFH``. Users who directly referenced the old macro name will need
     to update their code.
   - The RVV macro control has been refined. The single ``RISCV_MATH_VECTOR`` macro is now replaced by more
     fine-grained capability macros (``RISCV_MATH_VECTOR_ZVFH``, ``RISCV_MATH_VECTOR_ZVE32X``, etc.),
     which are derived from the ``__riscv_zvfh``, ``__riscv_zve32x``, etc. macros automatically defined
     by the compiler based on the ``--march`` option. See the **NMSIS-DSP** and **NMSIS-NN** sections below
     for details. All DSP and NN source files have been adapted to use the appropriate fine-grained macros.

.. warning::

   **VPU agnostic change**: RVV Intrinsic APIs have been updated to adapt to the VPU agnostic feature.
   Pay attention to cases where tail elements and non-mask elements are used in RVV calculation.

* **NMSIS-Core**

  - Completely reimplement 32-bit AMO intrinsic APIs in ``core_feature_base.h`` to fix concurrency issues and incorrect instruction suffixes (see important notice above)
  - Fix ``__ECLIC_SetModeIRQ`` in ``core_feature_eclic.h`` using wrong register (``ECLIC->SCTRL`` corrected to ``ECLIC->CTRL``)
  - Clear pending error status (RESC/FESC/BESC) before issuing Cluster Cache commands in ``MFlushCCache``, ``SFlushCCache``, and ``UFlushCCache`` in ``core_feature_cache.h``
  - Replace ``MLockDCacheLine`` with ``__LW`` + ``__RWMB`` in DCache ECC injection functions in ``core_feature_ecc.h``
  - Add precise ECC injection support in ``core_feature_iinfo.h``: new ``IINFO_ECC_INJ_WAY_Type`` union, ``IINFO_IsPreciseECCInjSupported()`` and ``IINFO_SetPreciseECCInjWay()`` APIs
  - Extend ``core_feature_smpcc.h`` with new SMPCC register types (``CC_INV_RANGE_Type``, ``CC_ECC_INJ_WAY_Type``, ``CC_ECC_INJ_ADDR_Type``, ``CC_ECC_INJ_DATA_Type``, ``IOCP_ATTR_RMP_Type``), new ``SMPCC_ClearBusErrPending()`` API, and update ``SMPCC_CCacheTramErrInject()`` / ``SMPCC_CCacheDramErrInject()`` to support precise ECC injection with an additional ``way`` parameter
  - Fix instruction descriptions in ``core_feature_dsp.h``
  - Add boundary check in ``__CTZ`` in ``core_compatiable.h`` to return ``__RISCV_XLEN`` when input is 0, preventing an infinite loop
  - Fix typos in CSR field comments in ``core_feature_base.h``: ``accesse`` to ``access``, ``privilede`` to ``privilege``, ``fisrt`` to ``first``, ``nestting`` to ``nesting``
  - Fix ``DisableSUCCM`` in ``core_feature_cache.h`` to use direct bitmask clearing (``SMPCC_CMD_CTRL_SUP_EN_Msk | SMPCC_CMD_CTRL_USE_EN_Msk``) instead of incorrect ``_VAL2FLD`` approach
  - Fix ``ECC_IsTLBSupportECC`` in ``core_feature_ecc.h`` to remove incorrect PLIC dependency, now directly checks ``mtlbcfginfo.b.ecc``
  - Fix ``ECC_IsTLBSingleBitErrorOccured`` and ``ECC_IsTLBDoubleBitErrorOccured`` in ``core_feature_ecc.h`` to use ``ECC_ERROR_RAMID_MASK_TLB`` instead of ``ECC_ERROR_RAMID_MASK_DLM``
  - Fix typos in ``core_feature_ecc.h``: ``Maintainence`` to ``Maintenance``, ``suppported`` to ``supported``
  - Add ``__ECLIC_VER`` macro in ``core_feature_eclic.h`` with default value of 1 for ECLIC version identification
  - Fix ``ssnpm`` field comment in ``core_feature_iinfo.h`` to correctly reference ``Ssnpm`` extension instead of ``Smnpm``
  - Improve PLIC memory map documentation and fix ``PLIC_SetThreshold`` macro signature (removed incorrect ``source`` parameter) and ``PLIC_CompleteContextInterrupt`` parameter description in ``core_feature_plic.h``
  - Fix indentation of ``#include "core_feature_spmp.h"`` in ``nmsis_core.h``

* **NMSIS-DSP**

  - Introduce fine-grained RVV capability macros to replace the single ``RISCV_MATH_VECTOR`` macro:

    - ``RISCV_MATH_VECTOR_ZVFH`` when ``defined(__riscv_zvfh)``
    - ``RISCV_MATH_VECTOR_ZVE32X`` when ``defined(__riscv_zve32x)``
    - ``RISCV_MATH_VECTOR_ZVE32F`` when ``defined(__riscv_zve32f)``
    - ``RISCV_MATH_VECTOR_ZVE64X`` when ``defined(__riscv_zve64x)``
    - ``RISCV_MATH_VECTOR_ZVE64F`` when ``defined(__riscv_zve64f)``
    - ``RISCV_MATH_VECTOR_ZVE64D`` when ``defined(__riscv_zve64d)``

  - Add RVV optimization for fast functions, including ComplexMathFunctions, FilteringFunctions, and MatrixFunctions
  - Adapt all DSP source files (~325 files) to use the appropriate fine-grained RVV macros
    instead of the single ``RISCV_MATH_VECTOR`` macro, ensuring each function only compiles RVV
    code for the minimum required vector extension

* **NMSIS-NN**

  - Add fine-grained RVV capability macros in ``riscv_nn_math_types.h``, consistent with NMSIS-DSP
  - Adapt all NN source files (~56 files) to use the appropriate fine-grained RVV macros
  - Narrow the RVV guard for ``riscv_nn_requantize`` RVV helper functions in ``riscv_nnsupportfunctions.h``
    from ``RISCV_MATH_VECTOR`` to ``RISCV_MATH_VECTOR_ZVE32X``, so these functions are only enabled
    when ZVE32X or higher is available

V1.5.0
------

This is the version of ``V1.5.0`` release.

.. important::

   - Please use with Nuclei RISC-V Toolchain 2025.10.
   - CFFT/RFFT functions for Q15/Q31/F16/F32 have changed function signatures when the RVV extension is present. You need to provide an extra temporary buffer when calling these functions with RVV.
   - Avoid using functions listed in `Deprecated List`_, as they will be removed in future releases.
   - DCT4 functions are also listed in the `Deprecated List`_. The upstream removed these functions in commit: `4404d3e <https://github.com/ARM-software/CMSIS-DSP/commit/4404d3e65bd3>`_. However, we continue to provide these functions, but only when the RVV extension is not present.

.. warning::

   **NMSIS-NN Q-format APIs Deprecation Notice**: In the next version of NMSIS, all Q-format APIs in NMSIS-NN will be removed, no longer maintained, and will no longer be available. Please migrate to alternative APIs if you are currently using Q-format functions.


* **NMSIS-CORE**

  - Update ``core_feature_base.h`` with new CSR structures (``CSR_MSUBM_Type``, ``CSR_MMISCCTRL_Type``, ``CSR_MILMCTL_Type``, ``CSR_MECC_CTL_Type``, ``CSR_MDLMCTL_Type``, ``CSR_MMISC_CTL1_Type``), ``rv_counter_t`` type for n100, and fence barrier before CSR reads
  - Update ``core_feature_eclic.h`` with ECLICv2 support (shadow register APIs, S-mode pending control APIs, ``SAVE_SSUBM_VAR``/``RESTORE_SSUBM_VAR`` macros) and rename ``__TEE_PRESENT`` to ``__SMODE_PRESENT``
  - Update ``core_feature_timer.h`` with n100 support, **HDBG** bit position fix (4 to 3), **MTIME_SRC** bit position, and rename ``__TEE_PRESENT`` to ``__SMODE_PRESENT``
  - Update ``core_feature_pmp.h`` to support up to 64 PMP entries (changed from 16)
  - Update ``core_feature_fpu.h`` with FCSR save/restore in ``SAVE_FPU_CONTEXT`` and ``RESTORE_FPU_CONTEXT`` macros
  - Update ``core_feature_cache.h`` with Cluster Cache coherency APIs and SMPCC support
  - Update ``core_feature_dsp.h`` to fix variable shadowing (``result`` to ``__res``)
  - Update ``core_feature_pma.h`` with proper PMA region setup sequence and fence
  - Update ``riscv_encoding.h`` with ECLICv2 CSR bit definitions (``MSUBM``/``SSUBM``, ``CSR_PUSHXSUBM``, ``CSR_MCFG_INFO`` feature flags)
  - Update ``nmsis_bench.h`` for n100 support and correct L2 cache event definitions
  - Add ``core_feature_smpcc.h`` to support SMP and Cluster Cache related operations
  - Add ``core_feature_ecc.h`` to support ECC related operations
  - Add ``core_feature_iinfo.h`` to support IREGION INFO related operations

* **NMSIS-DSP**

  - Add missing functions ``riscv_fir_decimate_f64``, ``riscv_fir_decimate_init_f64`` and ``riscv_mat_init_f64``
  - Add a new test framework for DSP library validation, see ``NMSIS/DSP/Testing/``
  - Fix ``riscv_abs_q15`` which can't handle ``-32768`` when using the P extension
  - Fix ``riscv_cmplx_conj`` and ``riscv_quaterinion_conjugate_f32`` that mixed up the element count with the complext/quaterinion number count.
  - Fix ``riscv_correlate`` producing incorrect results when ``len(srcB) < len(srcA)`` with the Vector extension
  - Fix ``riscv_absmin_no_idx`` to use the correct ``blkCnt``
  - Fix ``riscv_fir_decimate_q15`` using the wrong variable
  - Fix ``riscv_mat_mult_q15`` to use the correct rows of matrix
  - Fix ``riscv_mat_solve_upper_triangular_f64`` to use the correct ``bstride``
  - Fix ``riscv_conv_partial_f32`` to use the correct ``vblkCnt``
  - Fix ``riscv_quaternion_conjugate_f32`` to use the correct element count
  - Fix ``riscv_cfft_radix4_q31.c`` producing incorrect results
  - Fix ``riscv_power_q31`` output scaling, which should be in Q2.48 format
  - Fix ``riscv_cfft_q15`` using the wrong variable
  - Fix ``riscv_scale_q15`` functional error when optimized with rv64 P extension
  - Add ``riscv_vec_math.h`` and ``riscv_vec_math_f16.h`` providing f16/f32 RVV-accelerated math functions (exp, log, sin, cos, pow, tanh, etc.)
  - Add multiple library build configurations for Nuclei n100 and n200 CPU
  - Synchronize with the CMSIS-DSP v1.17.0 release, incorporating the following updates:

      - Increase sine table precision from 9 to 10 decimal places in ``riscv_common_tables.c``.
      - Add ``riscv_transform_buffer_sizes.c`` to get the buffer sizes needed for transform functions.
      - Introduce new macros: ``RISCV_MATH_AUTOVECTORIZE``, ``RISCV_MFCC_USE_CFFT`` and ``RISCV_DSP_TABLE_ATTRIBUTE``.
      - Remove redundant test in ``riscv_atan2_q15``.
      - Fix an overflow risk of ``riscv_div_int64_to_int32`` and add result saturation.
      - Miscellaneous minor modifications, mostly code formatting, which do not affect the functionality but can ease future maintenance.

  - Add RVV optimization for CFFT/RFFT functions, and also change the function signature when RVV extension is present.
  - DCT4 functions are no longer supported when RVV extension is present due to the function signature of RFFT has changed.
  - Add new test suite TransformRVVC Q15/Q31/F16/F32 for new RVV CFFT functions and skip the old incompatible tests.

* **NMSIS-NN**

  - Add multiple library build configurations for Nuclei n100 and n200 CPU

* **Build System**

  - Enable different toolchain support to build DSP and NN library, you can pass **TOOLCHAIN=nuclei_llvm** or **TOOLCHAIN=terapines** to build for different toolchain when generate library
  - Gitlab CI introduced support for build library for **nuclei_gnu**, **nuclei_llvm** and **terapines** toolchain

* **Tools**

  - Add ``pyparsing`` pip packages required by DSP Testing framework

V1.4.1
------

This is the version of ``V1.4.1`` release.

* **NMSIS-Core**

  - Replace ``__ASSEMBLY__`` with ``__ASSEMBLER__`` to match with gcc predefined asm macro
  - Optimize ``__STATIC_FORCEINLINE`` to ``__STATIC_INLINE`` in NMSIS Core header files to avoid un-necessary inline to save code size

V1.4.0
------

This is the version of ``V1.4.0`` release.

* **NMSIS-Core**

  - Fix wrong macro ``PLIC_GetThreshold`` & ``PLIC_GetThreshold_S`` implementation for ``core_feature_plic.h``
  - Add ``MTIME_SRW_CTRL`` bitfields in **SysTimer_Type** structure for ``core_feature_timer.h``
  - Optimize ECLIC API for better code performance in ``core_feature_eclic.h``
  - Add SSTC support in ``core_feature_timer.h``, a new macro called ``__SSTC_PRESENT`` is added
  - Update and add more CSR Union types
  - Add more CSR macros such shartid csr, worldguard csrs, and related csr bitfield macro
  - Add the ``BENCH_XLEN_MODE`` macro to enable more accurate cycle and HPM counter measurements for **RV32**,
    when ``BENCH_XLEN_MODE`` is enabled, the cycle/instret/time/hpm_counter will be 32 bits for rv32 and 64 bits for rv64.
  - Fix return type error of ``__get_hpm_counter``
  - Add new APIs to read ``cycle/instret/time/hpm_counter`` with ``XLEN`` bits:

    - ``unsigned long __read_cycle_csr()``
    - ``unsigned long __read_instret_csr()``
    - ``unsigned long __read_time_csr()``
    - ``unsigned long __read_hpm_counter(unsigned long idx)``
  - Fix ``__clear_core_irq_pending`` and ``__clear_core_irq_pending_s`` implementation in ``core_feature_base.h``
  - Fix ``__enable_sw_irq_s`` implementation in ``core_feature_base.h``
  - Add PMA(Physical Memory Attribute) APIs for managing attribute type(Device/Non-Cacheable/Cacheable) of memory regions when **__PMA_PRESENT=1**
  - Fix and update HPM v1 event name macros in ``nmsis_bench.h``, especially ``EVENT_INSTRUCTION_COMMIT_JAL_PREDICTION_FAIL`` not existed in hardware due to document error
  - Add new PMU v1 and v2 event macros in ``nmsis_bench.h``
  - Add ``flushpipe`` and ``fence`` in each ccm operation api in ``core_feature_cache.h``

* **NMSIS-NN**

  - Sync with CMSIS-NN v7.0.0
  - Add new testcases for NN library testing
  - Add script to generate ``reflib`` by renaming symbols
  - Fix data overflow when ``rhs_offset=128`` in ``riscv_nn_vec_mat_mult_t_s8``
  - Add new test framework for NN library testing, see ``NMSIS/NN/Tests/UnitTest/``
  - Update prebuilt NN Library and example IAR workbench projects and remove NN reference library IAR project

* **NMSIS-DSP**

  - Fix undefined ``blkCnt`` when ``LOOPUNROLL=OFF``
  - Update prebuilt DSP Library IAR workbench projects

* **Documentation**

  - Update Core/DSP/NN documentation to match latest update.
  - Device templates are directly copied from `nuclei sdk evalsoc`_
  - Device templates and its documentation will be deprecated, please refer to `nuclei sdk evalsoc` implementation

V1.3.1
------


This is the version of ``V1.3.1`` release.


* **NMSIS-Core**

  - Fix Cache CCM related API compile fail using c++ compiler
  - **mfp16mode** csr is renamed to **mmisc_ctl1** due to hw changes

* **NMSIS-NN**

  - Update get started guide for build NMSIS-NN library
  - Fix testcases in NN/Tests/Cases/full: ``riscv_elementwise_mul_acc_s16`` and ``riscv_elementwise_mul_s16_batch_offset``
  - Sync cmake file changes
  - Update IAR prebuilt NN library and example projects

* **NMSIS-DSP**

  - Optimize fredsum, use less fredsum and more fmacc for rvv implementation
  - Sync cmake file changes
  - Update IAR prebuilt DSP library and example projects


V1.3.0
------

This is the version of ``V1.3.0`` release.

* **NMSIS-Core**

  - Add more ECC related macros for ``milm_ctl/mdlm_ctl/mcache_ctl`` csr
  - Add plic related API support in ``core_feature_plic.h``
  - Fix ``core_feature_cidu.h`` which wrongly included ``math.h`` which is not required

* **Build System**

  - Change ``TOOLCHAIN`` to ``LIBTYPE`` in ``Makefile.build`` and ``Makefile.nmsis`` located in ``NMSIS/Scripts/Build/``

* **NMSIS-DSP**

  - Sync with CMSIS-DSP Library v1.16.2
  - Add initial version of NMSIS DSP Benchmark
  - Fix bug found for ComplexMathFunctions when RISCV_MATH_LOOPUNROLL not defined

* **NMSIS-NN**

  - Sync with CMSIS-NN library v6.0.0
  - Add initial version of NMSIS NN benchmark
  - Roll back p-ext optimized version for function ``riscv_nn_vec_mat_mult_t_svdf_s8``

* **Nuclei AI Library**

  - Introduced RVV optimized AI operators implementation which can be found in https://github.com/Nuclei-Software/nuclei-ai-library

V1.2.1
------

This is the version ``V1.2.1`` release.

* **NMSIS-Core**

  - Fix and update many CSR type define structure defined in ``core_feature_base.h``
  - Fix protection type error in PMP/sPMP ``__set_PMPENTRYx/__set_sPMPENTRYx`` API
  - Add SMPU support in ``core_feature_spmp.h``
  - Fix wrong CLIC macros defined in ``core_feature_eclic.h``
  - Update RISC-V DSP intrinsic API and its comments

* **NMSIS-DSP**

  - Sync with CMSIS-DSP library(CMSIS-DSP v1.15.0, commit id:8f8bb8d5)
  - Add a few Nuclei DSP N2 intrinsic APIs in ``core_feature_dsp.h``, they are: ``__RV_DPACK32``, ``__RV_DSUNPKD810``, ``__RV_DSUNPKD820``,
    ``__RV_DSUNPKD830``, ``__RV_DSUNPKD831``, ``__RV_DSUNPKD832``, ``__RV_DZUNPKD810``, ``__RV_DZUNPKD820``, ``__RV_DZUNPKD830``,
    ``__RV_DZUNPKD831``, ``__RV_DZUNPKD832``. And change ``__RV_DPKBB32`` to ``__RV_DPACK32`` for better performance
  - Unified instruction naming style in ``core_feature_dsp.h``, such as: change ``DSMMULU`` to ``DSMMUL.u``, change ``DKWMMULU`` to ``DKWMMUL.u``,
    change ``DKMMACU`` to ``DKMMAC.u``, change ``DKMMSBU`` to ``DKMMSB.u``, change ``DSMAQASU`` to ``DSMAQA.SU``, change ``DDSMAQASU`` to ``DDSMAQA.SU``
  - Optimize the rvv implementation of some MatMult and Complex MatMult functions
  - Fixed some doc erros in ``core_feature_dsp.h``
  - Fixed ``riscv_lms_q31.c`` rvv bug

* **NMSIS-NN**

  - Sync with CMSIS-NN library(CMSIS-NN v5.0.0, commit id:bfc54edb)
  - Optimize some functions with Nuclei DSP N3 instruction(such as: riscv_convolve_s8, riscv_fully_connected_s8, etc.)
  - Optimize the rvv implementation of fullyconnect s8 function
  - Fixed ``riscv_nn_softmax_common_s8.c`` rvv bug

* **CI**

  - Nuclei SDK use 0.6.0 release version, SOC still use evalsoc.

* Documentation

  - Update sphinx and doxygen document version to 1.2.1


V1.2.0
------

This is the version ``V1.2.0`` release.

.. note::

    - This 1.2.0 version will no longer support old gcc 10 verison, and it now only support Nuclei Toolchain 2023.10
      (gcc13 and clang17) or later. The major changes that can be felt are as follows:

    - The prefix of toolchain has changed from ``riscv-nuclei-elf-`` to ``riscv64-unknown-elf-``
    - The ``-march`` option has changed a lot, see https://github.com/riscv-non-isa/riscv-toolchain-conventions/pull/26, for examples:

      - ``b`` extension changed to ``_zba_zbb_zbc_zbs`` extension,
      - ``p`` extension changed to ``_xxldsp`` , ``_xxldspn1x`` , ``_xxldspn2x`` , ``_xxldspn3x`` extensions which means
        stardard DSP extension, Nuclei N1, N2, N3 DSP extensions
      - ``v`` extension changed to ``v``, ``_zve32f``, ``_zve64f`` extensions

      These extensions also can be combined in a certain order, please be cautious

    - The name of Libraries has changed with ``-march``, for examples, the library named ``libnmsis_dsp_rv32imacb.a`` is now named
      ``libnmsis_dsp_rv32imac_zba_zbb_zbc_zbs.a`` since ``b`` extension changed to ``_zba_zbb_zbc_zbs``

  - NMSIS v1.2.0 should be used with Nuclei SDK v0.5.0 or later
  - RVV intrinsic APIs is update to v0.12.0, please visit `rvv-intrinsic-doc <https://github.com/riscv-non-isa/rvv-intrinsic-doc/releases/tag/v0.12.0>`_


* **NMSIS-Core**

  - Add more Nuclei DSP N1/N2/N3 intrinsic APIs and fix some intrinsic API definition and descriptions in ``core_feature_dsp.h``
  - Add basic IAR support for NMSIS Core header files and device template, for sample usage, see Nuclei SDK 0.5.0 release
  - Fix missing break in ``__set_hpm_event`` function API in core_feature_base.h, which affected the nmsis_bench.h
  - Use IAR custom instruction and IAR P-ext 0.5.0 support to support Nuclei DSP extension based on P-ext 0.5.4, see changes maded in ``core_feature_dsp.h``, only Xxldsp is supported, no N1/N2/N3 supported, and some instructions can't be supported using custom instruction, but in future, we will cooperate with IAR to do full Nuclei DSP support
  - Add more CSRs definition according to Nuclei ISA updates such as Zc/stack check
  - No more bitmanip extension intrinsic header <rvintrin.h> for gcc13
  - Fix __RV_CLAMP macro and add __MACHINE/SUPERVISOR/USER_INTERRUPT macros
  - Add __get_hart_index and SysTimer_GetHartID and modify __get_hart_id API
  - In <Device.h>, we introduced __HARTID_OFFSET and __SYSTIMER_HARTID macro to represent timer hart index relation with cpu hartid for AMP SoC
  - Clean compiler warning of NMSIS-Core header files
  - Fix Cache CCM API missing return value in some case

* **NMSIS-DSP**

  - Defined ``NUCLEI_DSP_DEFAULT``, ``NUCLEI_DSP_N1``, ``NUCLEI_DSP_N2``, ``NUCLEI_DSP_N3`` in ``riscv_math_types.h``
    according to gcc options. This means that if compile with ``--march=rv32imafc_xxldspn1x``, the ``NUCLEI_DSP_N1`` will defined,
    if compile with ``--march=rv32imafc_xxldspn2x``, the ``NUCLEI_DSP_N1`` and ``NUCLEI_DSP_N2`` will defined, and so on
  - Optimize some functions with DSP N1/N2/N3 (such as FilteringFunctions, TransformFunctions, ComplexMathFunctions)
  - RVV intrinsic APIs is update to v0.12.0
  - Add f16 support(include f16 rvv extension support)
  - Fix the use of expd80 instruction(Nuclei default dsp instruction)
  - Fix some testcases bugs(such as MatrixFunctions, TransformFunctions)

* **NMSIS-NN**

  - Defined ``NUCLEI_DSP_DEFAULT``, ``NUCLEI_DSP_N1``, ``NUCLEI_DSP_N2``, ``NUCLEI_DSP_N3`` in ``riscv_nn_math_types.h``
    according to gcc options
  - RVV intrinsic APIs is update to v0.12.0
  - Clean code(nnref lib)

* **Build System**

  - Toolchain change to gcc13, The prefix of toolchain has changed to ``riscv64-unknown-elf-``, old gcc10 ``riscv-nuclei-elf-gcc`` changed to gcc 13 ``riscv64-unknown-elf-gcc``
  - Add ci configurations to support different instruction combinations, please check ``Scripts/Build/nmsis_dsp.json`` and ``Scripts/Build/nmsis_nn.json``
  - Library naming scheme changed due to march changes, which means the library name will not be compatiable with previous release, check dsp/nn get started guide for details
  - F16 library build is supported now when zfh/zvfh extension enabled

* **CI**

  - Change NMSIS to use Nuclei SDK evalsoc as ci run target, demosoc is removed in 0.5.0 Nuclei SDK release.
  - Spilt DSP and NN test jobs to reduce ci running time
  - Build DSP/NN library in one job now, since N1/N2/N3 library naming are different, and library build speed for risc-v vector increased now

V1.1.1
------

This is the version ``V1.1.1`` release.

* **NMSIS-Core**

  - Add CIDU support via core_feature_cidu.h, and ``__CIDU_PRESENT`` macro is required in ``<Device>.h`` to represent CIDU present or not
  - Add macros of HPM m/s/u event enable, events type, events idx
  - Fix define error of HPM_INIT macro
  - Update systimer/pmp/spmp/eclic API comment and implementation
  - Add Cache ECC related APIs
  - Due to mhartid csr update, two new API added called ``__get_hart_id`` and ``__get_cluster_id``

    - mhartid in Nuclei RISC-V processor are now used to present cluster id and hart id
    - bit 0-7 is used for hart id in current cluster
    - bit 8-15 is used for cluster id of current cluster

* **NMSIS-DSP**

  - Sync with CMSIS-DSP library(branch:main, commit id:1d9e38a, after CMSIS-DSP v1.14.4)
  - Optimize some functions with RVV(such as: ComplexMathFunctions, FilteringFunctions, MatrixFunctions, StatisticsFunctions, etc.)
  - Some bugfix(riscv_mat_inverse_f32.c rvv fix, riscv_offset_q15.c p fix, riscv_fir_q15.c rvv fix etc.)

* **NMSIS-NN**

  - Sync with CMSIS-NN library(branch:main, commit id:61d1bb6, CMSIS-NN v4.1.0)
  - Compile independent, no longer depend on NMSIS-DSP
  - Optimize some functions with RVV(such as: ActivationFunctions, FullyConnectedFunctions, PoolingFunctions, etc.)
  - Some bugfix that make tflite-micro test successfully

* Documentation

  - Update sphinx and doxygen document version to 1.1.1
  - Use mathjax to render latex formulas instead of latex, which can avoid strange compile error
  - Change dsp/nn sphinx rst document structure to match dsp/nn doxygen documentation update

* NPK

  - Add ``nmsis_dsp_nn`` choice for ``nmsislibsel``, it will select nmsis dsp and nn library
  - ``nmsis_nn`` library no longer select dsp library, since now it can live without dsp library

V1.1.0
------

This is the version ``V1.1.0`` release of Nuclei MCU Software Interface Standard(NMSIS).

* **NMSIS-Core**

  - Add ``nmsis_bench.h`` for benchmark and hpm helper functions.
  - Add hpm related API
  - Update ``riscv_encoding.h`` for latest riscv changes.
  - Add ``core_feature_spmp.h`` for TEE/sPMP unit.
  - Add more Nuclei DSP N1/N2/N3 intrinsic APIs in ``core_feature_dsp.h``
  - Bring SMP/AMP support in ``core_feature_eclic.h`` and ``core_feature_timer.h``

* **NMSIS-DSP**

  - Sync with DSP library in CMSIS 5.9.0 release.
  - Add experimental RV32 Vector support.
  - Optimize with RVP/RVV for DSP library.

* **NMSIS-NN**

  - Sync with NN library in CMSIS 5.9.0 release.
  - Add experimental RV32 Vector support.
  - Optimize with RVP/RVV for NN library.

* **Build System**

  - **DSP64** is removed, and replaced by **NUCLEI_DSP_N1**, which means Nuclei DSP N1 extension present.
  - **NUCLEI_DSP_N2** and **NUCLEI_DSP_N3** are introduced to standard for Nuclei DSP N2/N3 extension present.
  - Now you build different DSP/NN library optimized Nuclei DSP N1/N2/N3 via command such as ``make NUCLEI_DSP=N1 gen``
  - Add ``nmsis_help`` make target to show help message to build nmsis dsp/nn library.
  - Add ``check_build`` and ``check_run`` make target for locally build or run on a small test suite configuration.
  - Add fpga related test script located in ``Scripts/Configs/fpga/``.
  - Fix bugs found in ``nlbuild.py`` script.

* **Device Tempates**

  - Update Device templates to support SMP/AMP and new linker script changes to align with Nuclei SDK 0.4.0

* **CI**

  - Misc changes for github and gitlab ci, see commit history
  - gitlab ci will now test ``NUCLEI_DSP=NO/N1/N2/N3`` cases and also check rv32 with VPU for DSP/NN test cases

* **Documentation**

  - Update Core/DSP/NN documentation

* **Misc**

  - Nuclei SDK 0.4.0 will use NMSIS 1.1.0

V1.0.4
------

This is the version ``V1.0.4`` release of Nuclei MCU Software Interface Standard(NMSIS).

* **NMSIS-Core**

  - add ``__CCM_PRESENT`` macro in NMSIS-Core, if CCM hardware unit is present in your CPU,
    ``__CCM_PRESENT`` macro need to be set to 1 in ``<Device>.h``
  - Fixed mtvec related api comment in ``core_feature_eclic.h``
  - Add safely write mtime/mtimecmp register for 32bit risc-v processor
  - rearrage #include header files for all NMSIS Core header files
  - removed some not good #pragma gcc diagnostic lines in ``nmsis_gcc.h``

* **NMSIS-DSP**

  - Add initial bitmainp extension support
  - Fix bug in riscv_cmplx_mult_cmplx_q15 function when XLEN=64

* **NMSIS-NN**

  - Add initial bitmainp extension support
  - Change riscv_maxpool_q7_HWC implementation for rvv
  - Re-org NN_Lib_Tests to Tests

* **Build System**

  - Change minimal version of cmake to 3.14
  - Add REBUILD=0 to reuse previous generated Makefile

* **Device Tempates**

  - Fix bss section lma and vma not aligned and tbss space not reserved

* **CI**

  - Change NMSIS to use Nuclei SDK demosoc as ci run target
  - only run ci on master/develop branch

* **Documentation**

  - Update get started guide for dsp/nn library

V1.0.3
------

This is the official release version ``V1.0.3`` release of Nuclei MCU Software Interface Standard(NMSIS).

This release is only supported by Nuclei GNU Toolchain 2022.01 and its later version,
since it required intrinsic header files in RISC-V GCC for B/P/V extensions.

The following changes has been made since ``V1.0.2``.

* **Documentation**

  - Update NMSIS Core/DSP/NN related documentation

* **Device Templates**

  - Add ``__INC_INTRINSIC_API``, ``__BITMANIP_PRESENT`` and ``__VECTOR_PRESENT`` in ``<Device>.h``
  - Add more REG/ADDR/BIT access macros in ``<Device>.h``
  - Update linker script for ``<Device>.ld`` for Nuclei C Runtime Library
  - Add tp register initialization and add early exception setup during startup in ``startup_<Device>.S``
  - Adding support for Nuclei C Runtime library

* **NMSIS-Core**

  - Update ``core_feature_eclic.h``, ``core_feature_timer.h`` and ``core_feature_dsp.h``
  - Added ``core_feature_vector.h`` and ``core_feature_bitmainp.h``
  - Add more nuclei customized csr in ``riscv_encoding.h``
  - Include rvb/rvp/rvv header files when __INC_INTRINSIC_API = 1

* **NMSIS-DSP/NN**

   - Add support for Nuclei GNU Toolchain 2021.12
   - Add new build system to generate NMSIS DSP and NN library
   - Update cmake files for both DSP and NN library
   - No need to define ``__RISCV_FEATURE_DSP`` and ``__RISCV_FEATURE_VECTOR`` when using DSP or NN library,
     it will be defined in ``riscv_math_types.h`` via the predefined macros in Nuclei RISC-V gcc 10.2
   - Rename ``RISCV_VECTOR`` to ``RISCV_MATH_VECTOR``
   - Fix FLEN and XLEN mis-usage in library

V1.0.2
------

This is the official release version ``V1.0.2`` release of Nuclei MCU Software Interface Standard(NMSIS).

The following changes has been made since ``V1.0.1``.

* **Documentation**

  - Update NMSIS Core/DSP/NN related documentation

* **Device Templates**

   - DOWNLOAD_MODE_xxx macros are removed from riscv_encoding.h, it is now defined as enum in ``<Device.h>``, and
     can be customized by soc vendor.
   - startup code now don't rely on DOWNLOAD_MODE macro, instead it now rely on a new macro called VECTOR_TABLE_REMAPPED,
     when VECTOR_TABLE_REMAPPED is defined, it means the vector table's lma != vma, such as vector table need to be
     copied from flash to ilm when boot up
   - Add more customized csr of Nuclei RISC-V Core
   - Add **BIT**, **BITS**, **REG**, **ADDR** related macros in ``<Device.h>``

* **NMSIS-Core**

   - Nuclei Cache CCM operation APIs are now introduced in core_feature_cache.h
   - Update NMSIS-Core header files

* **NMSIS-DSP/NN**

   - Merged the official CMSIS 5.8.0 release, CMSIS-DSP 1.9.0, CMSIS-NN 3.0.0
   - RISC-V Vector extension and P-extension support for DSP/NN libraries are added

V1.0.2-RC2
----------

This is the release candidate version ``V1.0.2-RC2`` release of Nuclei MCU Software Interface Standard(NMSIS).

The following changes has been made since ``V1.0.2-RC1``.

* **Documentation**

  - Update NMSIS Core/DSP/NN related documentation

V1.0.2-RC1
----------

This is the release candidate version ``V1.0.2-RC1`` release of Nuclei MCU Software Interface Standard(NMSIS).

The following changes has been made since ``V1.0.1``.

* **Device Templates**

   - DOWNLOAD_MODE_xxx macros are removed from riscv_encoding.h, it is now defined as enum in ``<Device.h>``, and
     can be customized by soc vendor.
   - startup code now don't rely on DOWNLOAD_MODE macro, instead it now rely on a new macro called VECTOR_TABLE_REMAPPED,
     when VECTOR_TABLE_REMAPPED is defined, it means the vector table's lma != vma, such as vector table need to be
     copied from flash to ilm when boot up
   - Add **BIT**, **BITS**, **REG**, **ADDR** related macros in ``<Device.h>``

* **NMSIS-Core**

   - Nuclei Cache CCM operation APIs are now introduced in core_feature_cache.h

* **NMSIS-DSP/NN**

   - Merged the official CMSIS 5.8.0 release, CMSIS-DSP 1.9.0, CMSIS-NN 3.0.0
   - RISC-V Vector extension and P-extension support for DSP/NN libraries are added


V1.0.1
------

This is the official ``V1.0.1`` release of Nuclei MCU Software Interface Standard(NMSIS).

The following changes has been maded since ``V1.0.1-RC1``.

* **Device Templates**

  - I/D Cache enable assemble code in startup_<Device>.S are removed now
  - Cache control updates in System_<Device>.c

    - I-Cache will be enabled if __ICACHE_PRESENT = 1 defined in <Device.h>
    - D-Cache will be enabled if __DCACHE_PRESENT = 1 defined in <Device.h>


V1.0.1-RC1
----------

This is release candidate version ``V1.0.1-RC1`` of NMSIS.


* **NMSIS-Core**

  - Add RISC-V DSP 64bit intrinsic functions in ``core_feature_dsp.h``
  - Add more CSR definitions in ``riscv_encoding.h``
  - Update arm compatiable functions for RISC-V dsp instruction cases in ``core_compatiable.h``

* **NMSIS-DSP**

  - Optimize RISC-V 32bit DSP library implementation
  - Add support for Nuclei RISC-V 64bit DSP SIMD instruction for DSP library
  - Add test cases used for DSP library testing, mainly for internal usage
  - Change the examples and tests to use Nuclei SDK as running environment

* **NMSIS-NN**

  - Add support for Nuclei RISC-V 64bit DSP SIMD instruction for NN library
  - Change the examples and tests to use Nuclei SDK as running environment

* **Device Templates**

  - Add ``DDR DOWNLOAD_MODE`` in device templates
  - Modifications to ``startup_<Device>.S`` files

    - ``_premain_init`` is added to replace ``_init``
    - ``_postmain_fini`` is added to replace ``_fini``

  - If you have implemented your init or de-init functions through ``_init`` or ``_fini``,
    please use ``_premain_init`` and ``_postmain_fini`` functions defined ``system_<Device>.c`` now

V1.0.0-beta1
------------

Main changes in release **V1.0.0-beta1**.

- **NMSIS-Core**

  - Fix ``SysTick_Reload`` implementation
  - Update ``ECLIC_Register_IRQ`` implementation to allow handler == NULL
  - Fix ``MTH`` offset from 0x8 to 0xB, this will affect function of ``ECLIC_GetMth`` and ``ECLIC_SetMth``
  - Fix wrong macro check in cache function
  - Add missing ``SOC_INT_MAX`` enum definition in Device template
  - In ``System_<Device>.c``, ECLIC NLBits set to ``__ECLIC_INTCTLBITS``,
    which means all the bits are for level, no bits for priority


V1.0.0-beta
-----------

Main changes in release **V1.0.0-beta**.

- **NMSIS-Core**

  - Fix error typedef of ``CSR_MCAUSE_Type``
  - Change ``CSR_MCACHE_CTL_DE`` to future value ``0x00010000``
  - Fix names in CSR naming, ``CSR_SCRATCHCSW`` -> ``CSR_MSCRATCHCSW``,
    and ``CSR_SCRATCHCSWL`` -> ``CSR_MSCRATCHCSWL``
  - Add macros in ``riscv_encoding.h``: ``MSTATUS_FS_INITIAL``, ``MSTATUS_FS_CLEAN``, ``MSTATUS_FS_DIRTY``

- **Documentation**

  - Fix an typo in *core_template_intexc.rst*
  - Add cross references of Nuclei ISA Spec
  - Update appendix
  - Refines tables and figures


V1.0.0-alpha.1
--------------

API changes has been maded to system timer.

- Start from Nuclei N core version 1.4, MSTOP register is renamed to MTIMECTL to provide more features

- Changes made to NMSIS/Core/core_feature_timer.h

  - MSTOP register name changed to MTIMECTL due to core spec changes
  - SysTimer_SetMstopValue renamed to SysTimer_SetControlValue
  - SysTimer_GetMstopValue renamed to SysTimer_GetControlValue
  - Add SysTimer_Start and SysTimer_Stop to start or stop system timer counter
  - SysTick_Reload function is introduced to reload system timer
  - Macro names started with SysTimer_xxx are changed, please check in the code.

- Removed unused lines of code in DSP and NN library source code which has unused macros which will not work for RISCV cores.

- Fix some documentation issues, mainly typos and invalid cross references.


V1.0.0-alpha
------------

This is the ``V1.0.0-alpha`` release of Nuclei MCU Software Interface Standard(NMSIS).

In this release, we have release three main compoments:

* **NMSIS-Core**: Standardized API for the Nuclei processor core and peripherals.

* **NMSIS-DSP**: DSP library collection optimized for the Nuclei Processors which has RISC-V SIMD instruction set.

* **NMSIS-NN**: Efficient neural network
  library developed to maximize the performance and minimize the memory footprint Nuclei Processors which has RISC-V SIMD instruction set.

We also released totally new `Nuclei-SDK`_ which is an SDK implementation based on the **NMSIS-Core** for Nuclei N/NX evaluation cores running on HummingBird Evaluation Kit.


.. _Nuclei-SDK: https://github.com/Nuclei-Software/nuclei-sdk
.. _nuclei sdk evalsoc: https://github.com/Nuclei-Software/nuclei-sdk/tree/master/SoC/evalsoc/Common
.. _Deprecated List: https://doc.nucleisys.com/nmsis/doxygen/dsp/html/deprecated.html
