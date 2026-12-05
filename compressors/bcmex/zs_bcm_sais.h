/* zpaq-std: bcm-ex links its own copy of libsais (libsais/, as bcm-ex ships it), and
   the program also links libbsc's and bz2-ng's. These renames keep the three apart; they
   are included before every bcm-ex source (-include in the Makefile). */
#ifndef ZS_BCM_SAIS_H
#define ZS_BCM_SAIS_H
#define libsais zs_bcm_libsais
#define libsais_bwt zs_bcm_libsais_bwt
#define libsais_bwt_aux zs_bcm_libsais_bwt_aux
#define libsais_bwt_aux_ctx zs_bcm_libsais_bwt_aux_ctx
#define libsais_bwt_ctx zs_bcm_libsais_bwt_ctx
#define libsais_bwt_cyclic zs_bcm_libsais_bwt_cyclic
#define libsais_bwt_cyclic_ctx zs_bcm_libsais_bwt_cyclic_ctx
#define libsais_create_ctx zs_bcm_libsais_create_ctx
#define libsais_ctx zs_bcm_libsais_ctx
#define libsais_free_ctx zs_bcm_libsais_free_ctx
#define libsais_gsa zs_bcm_libsais_gsa
#define libsais_gsa_ctx zs_bcm_libsais_gsa_ctx
#define libsais_int zs_bcm_libsais_int
#define libsais_lcp zs_bcm_libsais_lcp
#define libsais_plcp zs_bcm_libsais_plcp
#define libsais_plcp_gsa zs_bcm_libsais_plcp_gsa
#define libsais_plcp_int zs_bcm_libsais_plcp_int
#define libsais_unbwt zs_bcm_libsais_unbwt
#define libsais_unbwt_aux zs_bcm_libsais_unbwt_aux
#define libsais_unbwt_aux_ctx zs_bcm_libsais_unbwt_aux_ctx
#define libsais_unbwt_create_ctx zs_bcm_libsais_unbwt_create_ctx
#define libsais_unbwt_ctx zs_bcm_libsais_unbwt_ctx
#define libsais_unbwt_cyclic zs_bcm_libsais_unbwt_cyclic
#define libsais_unbwt_cyclic_ctx zs_bcm_libsais_unbwt_cyclic_ctx
#define libsais_unbwt_free_ctx zs_bcm_libsais_unbwt_free_ctx
#endif
