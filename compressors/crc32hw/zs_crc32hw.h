/* The CRC-32 of libdeflate (compressors/libdeflate, MIT) in the core, for crc32_16bytes(): folding with
   PCLMULQDQ / VPCLMULQDQ on x86 and PMULL / the CRC32 instructions on ARM, chosen at run time (slicing-by-8
   on a CPU without them). Its names go under zs_crc32hw_ so the full build, which links all of libdeflate
   too, does not have them twice. Same polynomial and same chaining as crc32_16bytes (crc in, crc out, 0 to
   start). */
#define libdeflate_crc32 zs_crc32hw
#define libdeflate_x86_cpu_features zs_crc32hw_x86_cpu_features
#define libdeflate_init_x86_cpu_features zs_crc32hw_init_x86_cpu_features
#define libdeflate_arm_cpu_features zs_crc32hw_arm_cpu_features
#define libdeflate_init_arm_cpu_features zs_crc32hw_init_arm_cpu_features
#define libdeflate_assertion_failed zs_crc32hw_assertion_failed
#define libdeflate_aligned_malloc zs_crc32hw_aligned_malloc
#define libdeflate_aligned_free zs_crc32hw_aligned_free
#define libdeflate_default_malloc_func zs_crc32hw_default_malloc_func
#define libdeflate_default_free_func zs_crc32hw_default_free_func
