.. _core_template_device_header:

Device Header File <Device.h>
=============================

.. caution::

    **Please be informed** that the **NMSIS-Core Device Templates** may not be updated in a timely manner and thus could become outdated.
    We suggest referring to the specific implementation of `evalsoc in the Nuclei SDK`_ for the latest reference template.
    This reference template may not be actively maintained in the future.

The :ref:`core_template_device_header` contains the following sections that are device specific:
  - :ref:`core_interrupt_num_def` provides interrupt numbers (IRQn) for all exceptions and interrupts of the device.
  - :ref:`nmsis_core_configuration` reflect the features of the device.
  - :ref:`core_device_periph_access` provides definitions for the :ref:`core_api_periph_access` to all device peripherals.
    It contains all data structures and the address mapping for device-specific peripherals.
  - **Access Functions for Peripherals (optional)** provide additional helper functions for peripherals that are useful
    for programming of these peripherals. Access Functions may be provided as inline functions or can be extern references
    to a device-specific library provided by the silicon vendor.

:ref:`nmsis_core_api` describes the standard features and functions of the :ref:`core_template_device_header` in detail.

.. _core_interrupt_num_def:

Interrupt Number Definition
---------------------------

:ref:`core_template_device_header` contains the enumeration :cpp:any:`IRQn_Type` that defines all exceptions and interrupts of the device.
  - Negative IRQn values represent processor core exceptions (internal interrupts).
  - Positive IRQn values represent device-specific exceptions (external interrupts). The first device-specific interrupt has the IRQn value 0.
    The IRQn values needs extension to reflect the device-specific interrupt vector table in the :ref:`core_template_startup_device_asm`.


The following example shows the extension of the interrupt vector table for the GD32VF103 device family.

.. code-block:: c
    :linenos:

    typedef enum IRQn {
        /******  N200 Processor Exceptions Numbers *********************************************/
        Reserved0_IRQn               =   0,     /*!<  Internal reserved                        */
        Reserved1_IRQn               =   1,     /*!<  Internal reserved                        */
        Reserved2_IRQn               =   2,     /*!<  Internal reserved                        */
        SysTimerSW_IRQn              =   3,     /*!<  System Timer SW interrupt                */
        Reserved3_IRQn               =   4,     /*!<  Internal reserved                        */
        Reserved4_IRQn               =   5,     /*!<  Internal reserved                        */
        Reserved5_IRQn               =   6,     /*!<  Internal reserved                        */
        SysTimer_IRQn                =   7,     /*!<  System Timer Interrupt                   */
        Reserved6_IRQn               =   8,     /*!<  Internal reserved                        */
        Reserved7_IRQn               =   9,     /*!<  Internal reserved                        */
        Reserved8_IRQn               =  10,     /*!<  Internal reserved                        */
        Reserved9_IRQn               =  11,     /*!<  Internal reserved                        */
        Reserved10_IRQn              =  12,     /*!<  Internal reserved                        */
        Reserved11_IRQn              =  13,     /*!<  Internal reserved                        */
        Reserved12_IRQn              =  14,     /*!<  Internal reserved                        */
        Reserved13_IRQn              =  15,     /*!<  Internal reserved                        */
        InterCore_IRQn               =  16,     /*!<  CCICI: CIDU Inter-processor interrupt    */
        L2Cache_IRQn                 =  17,     /*!<  CCERR: L2 Cache Bus/ECC Error interrupt  */
        BusError_IRQn                =  18,     /*!<  BWEI: Core Bus error interrupt           */

        /******  GD32VF103 Specific Interrupt Numbers ******************************************/
        WWDGT_IRQn                   =  19,     /*!< window watchDog timer interrupt           */
        LVD_IRQn                     =  20,     /*!< LVD through EXTI line detect interrupt    */
        TAMPER_IRQn                  =  21,     /*!< tamper through EXTI line detect           */
                     :       :
                     :       :
        CAN1_EWMC_IRQn               =  85,     /*!< CAN1 EWMC interrupt                       */
        USBFS_IRQn                   =  86,     /*!< USBFS global interrupt                    */
        SOC_INT_MAX,                            /*!< Number of total Interrupts                */
    } IRQn_Type;


.. _nmsis_core_configuration:

Configuration of the Processor and Core Peripherals
---------------------------------------------------

The :ref:`core_template_device_header` configures the |nuclei_core| and the core peripherals with
``#define`` that are set prior to including the file *nmsis_core.h*.

For recently released Nuclei 200/300/600/900 RISC-V CPU, the cpu private peripherals are also called
internal regions(IREGION) and the address spaces are continuous with fixed size, cpu will be configured with
only the base address of IREGION, such as ECLIC, TIMER, SMP, Cluster Cache, CIDU, PLIC unit, for more details,
please check Nuclei ISA Spec and related CPU databook.

The following tables list the ``#define`` along with the possible values for |nmsis_support_cores|.
If these ``#define`` are missing default values are used.

nmsis_core.h
^^^^^^^^^^^^

.. note::

   - ``__NUCLEI_N_REV`` and ``__NUCLEI_NX_REV`` are deprecated since 1.2.0, please use ``__NUCLEI_CPU_REV`` and ``__NUCLEI_CPU_SERIES`` now.
   - ``__HARTID_OFFSET`` and ``__SYSTIMER_HARTID`` is added since 1.2.0
   - ``CFG_SOC_CLUSTERID_OFS`` (default 8) and ``CFG_SOC_LOCAL_HARTID_MASK`` (derived, clamped to ``0x7FF``) configure the
     cluster id / local hart id bit-field split in the ``mhartid``/``shartid`` CSR. They should be defined in the SoC
     feature header ``socfeature.h``, which is included **before** ``nmsis_core.h`` via ``<Device>.h``; if not defined
     there, the default fallback values are used.
   - Four hart related concepts are distinguished in NMSIS-Core:

     - **full hart id** - returned by ``__get_hart_id()`` / ``__get_hart_id_s()``, the full ``mhartid``/``shartid`` value (cluster id + local hart id)
     - **cluster id** - returned by ``__get_cluster_id()`` / ``__get_cluster_id_s()``, ``mhartid`` shifted right by ``CFG_SOC_CLUSTERID_OFS``
     - **local hart id** - returned by the new ``__get_local_hart_id()`` / ``__get_local_hart_id_s()``, ``mhartid & CFG_SOC_LOCAL_HARTID_MASK``,
       this is the value that ``BOOT_HARTID`` (defined in ``<Device>.h``) compares against
     - **hart index** - returned by ``__get_hart_index()`` / ``__get_hart_index_s()``, local hart id minus ``__HARTID_OFFSET``,
       used to address per-hart resources (system timer MSIP/MTIMECMP, PLIC context, CIDU core id, SMPCC client id)

   - Please check Nuclei SDK evalsoc header file ``evalsoc.h`` for latest cpu macros.

.. _table_template_device_header_1:

.. table:: Macros used in nmsis_core.h
   :widths: 120, 70, 60, 200

   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | #define                | Value Range | Default    | Description                                                                                                   |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | | __NUCLEI_N_REV OR    || 0x0100 |   | 0x0100     | * For Nuclei N class device, define __NUCLEI_N_REV, for NX class device, define __NUCLEI_NX_REV.              |
   | | __NUCLEI_NX_REV      || 0x0104     |            | * Core revision number ([15:8] revision number, [7:0] patch number), 0x0100 -> 1.0, 0x0104 -> 1.4             |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __NUCLEI_CPU_REV       | -           | -          | Define Nuclei CPU Revision Number, such as 0x030A01 means v3.10.1.                                            |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __NUCLEI_CPU_SERIES    | -           | -          | Define Nuclei CPU Series, such as 0x0200, 0x0300, 0x0600, 0x0900 for 200/300/600/900 series.                  |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __IREGION_BASEADDR     | -           | -          | Define Nuclei CPU Internal Region Base Address.                                                               |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __HARTID_OFFSET        | -           | -          | Offset between local hart id (CFG_SOC_LOCAL_HARTID_MASK) and hart index for per-hart resources.               |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | CFG_SOC_CLUSTERID_OFS  | -           | 8          | Cluster id bit offset in mhartid/shartid, define in SoC socfeature.h before nmsis_core.h.                     |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | BOOT_HARTID            | -           | 0          | Boot hart local id in cluster, compare with __get_local_hart_id() in startup.                                 |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __SYSTIMER_PRESENT     | 0 .. 1      | 1          | Define whether Priviate System Timer is present or not. This SysTimer is a Memory Mapped Unit.                |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __SYSTIMER_BASEADDR    | -           | 0x18030000 | Base address of the System Timer Unit.                                                                        |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __CLINT_TIMER_BASEADDR | -           | 0x18040000 | Base address of the CLINT compatiable timer in System Timer Unit.                                             |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __SYSTIMER_HARTID      | -           | -          | Optional, if you cpu system only has one hart, and the timer hartid is known, you can set it to known value   |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __SSTC_PRESENT         | 0 .. 1      | 1          | Define whether Sstc(Supervisor-mode Timer Interrupts) extension is present or not                             |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __ECLIC_PRESENT        | 0 .. 1      | 1          | Define whether Enhanced Core Local Interrupt Controller (ECLIC) Unit is present or not                        |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __ECLIC_BASEADDR       | -           | 0x18020000 | Base address of the ECLIC unit.                                                                               |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __CIDU_PRESENT         | 0 .. 1      | 0          | Define whether Cluster Interrupt Distribution Unit (CIDU) is present or not                                   |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __CIDU_BASEADDR        | -           | 0x18050000 | Base address of the CIDU unit.                                                                                |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __ECLIC_INTCTLBITS     | 1 .. 8      | 1          | Define the number of hardware bits are actually implemented in the clicintctl registers.                      |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __ECLIC_INTNUM         | 1 .. 1024   | 1          | Define the total interrupt number(including the internal core interrupts) of ECLIC Unit                       |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __PLIC_PRESENT         | 0 .. 1      | 0          | Define whether Platform-Level Interrupt Controller (PLIC) Unit is present or not                              |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __PLIC_BASEADDR        | -           | 0x1C000000 | Base address of the  PLIC unit.                                                                               |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __SMPCC_PRESENT        | 0 .. 1      | 0          | Define whether SMP and Cluster Cache Unit is present or not                                                   |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __SMPCC_BASEADDR       | -           | 0x18040000 | Base address of the SMPCC unit.                                                                               |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __PLIC_INTNUM          | 1 .. 1024   | 1          | Define the total external interrupt number of PLIC Unit                                                       |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __PMP_PRESENT          | 0 .. 1      | 0          | Define whether Physical Memory Protection (PMP) Unit is present or not.                                       |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __PMP_ENTRY_NUM        | 8 or 16     | 8          | Define the numbers of PMP entries.                                                                            |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __TEE_PRESENT          | 0 .. 1      | 0          | Define whether TEE Unit is present or not.                                                                    |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __SPMP_PRESENT         | 0 .. 1      | 0          | Define whether SMode Physical Memory Protection (sPMP) Unit is present or not.                                |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __SPMP_ENTRY_NUM       | 8 or 16     | 8          | Define the numbers of sPMP entries.                                                                           |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __SMPU_PRESENT         | 0 .. 1      | 0          | Define whether SMode Memory Protection Unit (sMPU) Unit is present or not.                                    |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __SMPU_ENTRY_NUM       | 8 or 16     | 8          | Define the numbers of sMPU entries.                                                                           |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __FPU_PRESENT          | 0 .. 2      | 0          | Define whether Floating Point Unit (FPU) is present or not.                                                   |
   |                        |             |            |                                                                                                               |
   |                        |             |            | * 0: Not present                                                                                              |
   |                        |             |            | * 1: Single precision FPU present                                                                             |
   |                        |             |            | * 2: Double precision FPU present                                                                             |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __BITMANIP_PRESENT     | 0 .. 1      | 0          | Define whether Bitmainp Unit is present or not.                                                               |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __DSP_PRESENT          | 0 .. 1      | 0          | Define whether Digital Signal Processing Unit (DSP) is present or not.                                        |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __VECTOR_PRESENT       | 0 .. 1      | 0          | Define whether Vector Unit is present or not.                                                                 |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __ICACHE_PRESENT       | 0 .. 1      | 0          | Define whether I-Cache Unit is present or not.                                                                |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __DCACHE_PRESENT       | 0 .. 1      | 0          | Define whether D-Cache Unit is present or not.                                                                |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __CCM_PRESENT          | 0 .. 1      | 0          | Define whether Nuclei Cache Control and Mantainence Unit is present or not.                                   |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __PMA_PRESENT          | 0 .. 1      | 0          | Define whether Physical memory attribute Unit is present or not.                                              |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __PMA_CSR_NUM          | -           | 0          | Define the numbers of PMA CSR Number.                                                                         |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __PMA_SEC_CSR_NUM      | -           | 0          | Define the numbers of PMA Secure CSR Number.                                                                  |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __PMA_MACRO_PRESENT    | 0 .. 1      | 0          | Define whether Physical memory attribute rtl configuration macro is present or not.                           |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __HPM_PRESENT          | 0 .. 1      | 0          | Define whether High Performance Monitor(PMU) is present or not.                                               |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __HPM_VER              | -           | 1          | Define High Performance Monitor(PMU) version.                                                                 |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __NICE_PRESENT         | 0 .. 1      | 0          | Define whether NICE is present or not.                                                                        |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __VNICE_PRESENT        | 0 .. 1      | 0          | Define whether Vector NICE is present or not.                                                                 |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __INC_INTRINSIC_API    | 0 .. 1      | 0          | Define whether toolchain provided intrinsic api headers are included or not.                                  |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+
   | __Vendor_SysTickConfig | 0 .. 1      | 0          | If __SYSTIMER_PRESENT is 1, then the __Vendor_SysTickConfig can be set to 0, otherwise it can only set to 1.  |
   |                        |             |            |                                                                                                               |
   |                        |             |            | If this define is set to 1, then the default SysTick_Config and SysTick_Reload function is excluded.          |
   |                        |             |            |                                                                                                               |
   |                        |             |            | In this case, the file Device.h must contain a vendor specific implementation of this function.               |
   +------------------------+-------------+------------+---------------------------------------------------------------------------------------------------------------+


NMSIS Version and Processor Information
---------------------------------------

The following shows the defines in the *nmsis_core.h* file that may be used in the
:ref:`core_device_templates` to verify a minimum version or ensure that the right Nuclei N/NX/U/UX class is used.

.. _core_device_periph_access:

Device Peripheral Access Layer
------------------------------
The :ref:`core_template_device_header` contains for each peripheral:
  - Register Layout Typedef
  - Base Address
  - Access Definitions

The section :ref:`core_api_periph_access` shows examples for peripheral definitions.


Device.h Template File
----------------------

Here we provided ``Device.h`` template file as below:

.. literalinclude:: ../../../../Device/_Template_Vendor/Vendor/Device/Include/Device.h
    :language: c
    :linenos:

.. _evalsoc in the Nuclei SDK: https://github.com/Nuclei-Software/nuclei-sdk/tree/master/SoC/evalsoc/Common
