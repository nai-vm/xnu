#ifndef _VM_NAIOS_VM_OPT_H_
#define _VM_NAIOS_VM_OPT_H_

/*
 * naiOS VM compile-time optimization profile.
 * Toggle all naiOS guest VM defaults together via `-DNAIOS_VM_OPT=1|0`
 * (or `make NAIOS_VM_OPT=1|0`). Enabled by default for VMAPPLE builds.
 * Every knob remains individually overridable via kernel boot-args.
 */
#ifndef NAIOS_VM_OPT
#if defined(ARM64_BOARD_CONFIG_VMAPPLE)
#define NAIOS_VM_OPT 1
#else
#define NAIOS_VM_OPT 0
#endif
#endif

#if NAIOS_VM_OPT
/* Disable guest WKdm compressor & disk swap (avoid double-compression with host macOS). */
#define NAIOS_DEFAULT_DISABLE_COMPRESSOR     1
/* Enable HVC #0x4e42 guest free-page reporting to nai-vmm (probed safely at init). */
#define NAIOS_DEFAULT_FREE_PAGE_REPORT       1U
/* Cap clean unreferenced UBC file cache (auto speculative queue cap = 16 MiB). */
#define NAIOS_DEFAULT_FILE_CACHE_MAX_MB      128U
/* 128-page contiguous free-mask clusters + LIFO reuse + 128 KiB min sweep run. */
#define NAIOS_DEFAULT_FREE_MASKS             1U
#define NAIOS_DEFAULT_FREE_MASKS_LIFO        1U
#define NAIOS_DEFAULT_SWEEP_MIN_RUN_PAGES    8U
/* 10s spinlock / ticket-lock timeout for host scheduling & snapshot pause safety. */
#define NAIOS_DEFAULT_LOCK_TIMEOUT_US        10000000U
#else
#define NAIOS_DEFAULT_DISABLE_COMPRESSOR     0
#define NAIOS_DEFAULT_FREE_PAGE_REPORT       0U
#define NAIOS_DEFAULT_FILE_CACHE_MAX_MB      0U
#define NAIOS_DEFAULT_FREE_MASKS             0U
#define NAIOS_DEFAULT_FREE_MASKS_LIFO        0U
#define NAIOS_DEFAULT_SWEEP_MIN_RUN_PAGES    8U
#define NAIOS_DEFAULT_LOCK_TIMEOUT_US        0U
#endif

#endif /* _VM_NAIOS_VM_OPT_H_ */
