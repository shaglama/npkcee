/* <omp.h>: the functions of OpenMP that a program can call. The names, types and values are those of the OpenMP 5.2 specification, and the sizes are what GCC's
   libgomp takes. */
#ifndef __NPKCEE_OMP_H
#define __NPKCEE_OMP_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct { _Alignas(4) unsigned char __room[4]; } omp_lock_t;
typedef struct { _Alignas(8) unsigned char __room[16]; } omp_nest_lock_t;

typedef enum omp_sched_t {
    omp_sched_static = 1, omp_sched_dynamic = 2, omp_sched_guided = 3, omp_sched_auto = 4, omp_sched_monotonic = 0x80000000U
} omp_sched_t;

typedef enum omp_proc_bind_t {
    omp_proc_bind_false = 0, omp_proc_bind_true = 1, omp_proc_bind_primary = 2, omp_proc_bind_master = omp_proc_bind_primary, omp_proc_bind_close = 3, omp_proc_bind_spread = 4
} omp_proc_bind_t;

typedef enum omp_sync_hint_t {
    omp_sync_hint_none = 0, omp_lock_hint_none = omp_sync_hint_none, omp_sync_hint_uncontended = 1, omp_lock_hint_uncontended = omp_sync_hint_uncontended,
    omp_sync_hint_contended = 2, omp_lock_hint_contended = omp_sync_hint_contended, omp_sync_hint_nonspeculative = 4, omp_lock_hint_nonspeculative = omp_sync_hint_nonspeculative,
    omp_sync_hint_speculative = 8, omp_lock_hint_speculative = omp_sync_hint_speculative
} omp_sync_hint_t;
typedef omp_sync_hint_t omp_lock_hint_t;

typedef struct { _Alignas(8) char __room[16]; } omp_depend_t;
typedef enum omp_event_handle_t : __UINTPTR_TYPE__ { __omp_event_handle_t_max__ = __UINTPTR_MAX__ } omp_event_handle_t;
typedef enum omp_pause_resource_t { omp_pause_soft = 1, omp_pause_hard = 2, omp_pause_stop_tool = 3 } omp_pause_resource_t;
enum { omp_initial_device = -1, omp_invalid_device = -4 };

/* what a program can ask about the ways to other devices. There are none, so an object is always omp_interop_none */
typedef __INTPTR_TYPE__ omp_intptr_t;
typedef enum omp_interop_t : __UINTPTR_TYPE__ { omp_interop_none = 0, __omp_interop_t_max__ = __UINTPTR_MAX__ } omp_interop_t;
typedef enum omp_interop_fr_t {
    omp_ifr_cuda = 1, omp_ifr_cuda_driver = 2, omp_ifr_opencl = 3, omp_ifr_sycl = 4, omp_ifr_hip = 5, omp_ifr_level_zero = 6, omp_ifr_hsa = 7, omp_ifr_last = omp_ifr_hsa
} omp_interop_fr_t;
typedef enum omp_interop_property_t {
    omp_ipr_fr_id = -1, omp_ipr_fr_name = -2, omp_ipr_vendor = -3, omp_ipr_vendor_name = -4, omp_ipr_device_num = -5, omp_ipr_platform = -6, omp_ipr_device = -7, omp_ipr_device_context = -8,
    omp_ipr_targetsync = -9, omp_ipr_first = -9
} omp_interop_property_t;
typedef enum omp_interop_rc_t {
    omp_irc_no_value = 1, omp_irc_success = 0, omp_irc_empty = -1, omp_irc_out_of_range = -2, omp_irc_type_int = -3, omp_irc_type_ptr = -4, omp_irc_type_str = -5, omp_irc_other = -6
} omp_interop_rc_t;

typedef enum omp_allocator_handle_t : __UINTPTR_TYPE__ {
    omp_null_allocator = 0, omp_default_mem_alloc = 1, omp_large_cap_mem_alloc = 2, omp_const_mem_alloc = 3, omp_high_bw_mem_alloc = 4, omp_low_lat_mem_alloc = 5,
    omp_cgroup_mem_alloc = 6, omp_pteam_mem_alloc = 7, omp_thread_mem_alloc = 8, ompx_gnu_pinned_mem_alloc = 200,
    __omp_allocator_handle_t_max__ = __UINTPTR_MAX__
} omp_allocator_handle_t;
typedef enum omp_memspace_handle_t : __UINTPTR_TYPE__ {
    omp_default_mem_space = 0, omp_large_cap_mem_space = 1, omp_const_mem_space = 2, omp_high_bw_mem_space = 3, omp_low_lat_mem_space = 4, __omp_memspace_handle_t_max__ = __UINTPTR_MAX__
} omp_memspace_handle_t;
typedef enum omp_alloctrait_key_t {
    omp_atk_sync_hint = 1, omp_atk_alignment = 2, omp_atk_access = 3, omp_atk_pool_size = 4, omp_atk_fallback = 5, omp_atk_fb_data = 6, omp_atk_pinned = 7, omp_atk_partition = 8
} omp_alloctrait_key_t;
typedef enum omp_alloctrait_value_t {
    omp_atv_default = (__UINTPTR_TYPE__) -1, omp_atv_false = 0, omp_atv_true = 1, omp_atv_contended = 3, omp_atv_uncontended = 4, omp_atv_serialized = 5, omp_atv_sequential = 5, omp_atv_private = 6, omp_atv_all = 7,
    omp_atv_thread = 8, omp_atv_pteam = 9, omp_atv_cgroup = 10, omp_atv_default_mem_fb = 11, omp_atv_null_fb = 12, omp_atv_abort_fb = 13, omp_atv_allocator_fb = 14, omp_atv_environment = 15,
    omp_atv_nearest = 16, omp_atv_blocked = 17, omp_atv_interleaved = 18
} omp_alloctrait_value_t;
typedef struct omp_alloctrait_t { omp_alloctrait_key_t key; __UINTPTR_TYPE__ value; } omp_alloctrait_t;

/* threads and teams */
extern void omp_set_num_threads(int) __attribute__((__nothrow__));
extern int omp_get_num_threads(void) __attribute__((__nothrow__));
extern int omp_get_max_threads(void) __attribute__((__nothrow__));
extern int omp_get_thread_num(void) __attribute__((__nothrow__));
extern int omp_get_num_procs(void) __attribute__((__nothrow__));
extern int omp_in_parallel(void) __attribute__((__nothrow__));
extern void omp_set_dynamic(int) __attribute__((__nothrow__));
extern int omp_get_dynamic(void) __attribute__((__nothrow__));
extern void omp_set_nested(int) __attribute__((__nothrow__, __deprecated__));
extern int omp_get_nested(void) __attribute__((__nothrow__, __deprecated__));
extern void omp_set_schedule(omp_sched_t, int) __attribute__((__nothrow__));
extern void omp_get_schedule(omp_sched_t *, int *) __attribute__((__nothrow__));
extern int omp_get_thread_limit(void) __attribute__((__nothrow__));
extern void omp_set_max_active_levels(int) __attribute__((__nothrow__));
extern int omp_get_max_active_levels(void) __attribute__((__nothrow__));
extern int omp_get_supported_active_levels(void) __attribute__((__nothrow__));
extern int omp_get_level(void) __attribute__((__nothrow__));
extern int omp_get_ancestor_thread_num(int) __attribute__((__nothrow__));
extern int omp_get_team_size(int) __attribute__((__nothrow__));
extern int omp_get_active_level(void) __attribute__((__nothrow__));
extern int omp_get_cancellation(void) __attribute__((__nothrow__));
extern omp_proc_bind_t omp_get_proc_bind(void) __attribute__((__nothrow__));
extern int omp_get_num_places(void) __attribute__((__nothrow__));
extern int omp_get_place_num_procs(int) __attribute__((__nothrow__));
extern void omp_get_place_proc_ids(int, int *) __attribute__((__nothrow__));
extern int omp_get_place_num(void) __attribute__((__nothrow__));
extern int omp_get_partition_num_places(void) __attribute__((__nothrow__));
extern void omp_get_partition_place_nums(int *) __attribute__((__nothrow__));
extern void omp_set_affinity_format(const char *) __attribute__((__nothrow__));
extern __SIZE_TYPE__ omp_get_affinity_format(char *, __SIZE_TYPE__) __attribute__((__nothrow__));
extern void omp_display_affinity(const char *) __attribute__((__nothrow__));
extern __SIZE_TYPE__ omp_capture_affinity(char *, __SIZE_TYPE__, const char *) __attribute__((__nothrow__));
extern int omp_get_num_teams(void) __attribute__((__nothrow__));
extern int omp_get_team_num(void) __attribute__((__nothrow__));
extern void omp_set_num_teams(int) __attribute__((__nothrow__));
extern int omp_get_max_teams(void) __attribute__((__nothrow__));
extern void omp_set_teams_thread_limit(int) __attribute__((__nothrow__));
extern int omp_get_teams_thread_limit(void) __attribute__((__nothrow__));

/* tasks */
extern int omp_in_final(void) __attribute__((__nothrow__));
extern int omp_get_max_task_priority(void) __attribute__((__nothrow__));
extern int omp_in_explicit_task(void) __attribute__((__nothrow__));
extern void omp_fulfill_event(omp_event_handle_t) __attribute__((__nothrow__));

/* locks */
extern void omp_init_lock(omp_lock_t *) __attribute__((__nothrow__));
extern void omp_init_lock_with_hint(omp_lock_t *, omp_sync_hint_t) __attribute__((__nothrow__));
extern void omp_destroy_lock(omp_lock_t *) __attribute__((__nothrow__));
extern void omp_set_lock(omp_lock_t *) __attribute__((__nothrow__));
extern void omp_unset_lock(omp_lock_t *) __attribute__((__nothrow__));
extern int omp_test_lock(omp_lock_t *) __attribute__((__nothrow__));
extern void omp_init_nest_lock(omp_nest_lock_t *) __attribute__((__nothrow__));
extern void omp_init_nest_lock_with_hint(omp_nest_lock_t *, omp_sync_hint_t) __attribute__((__nothrow__));
extern void omp_destroy_nest_lock(omp_nest_lock_t *) __attribute__((__nothrow__));
extern void omp_set_nest_lock(omp_nest_lock_t *) __attribute__((__nothrow__));
extern void omp_unset_nest_lock(omp_nest_lock_t *) __attribute__((__nothrow__));
extern int omp_test_nest_lock(omp_nest_lock_t *) __attribute__((__nothrow__));

/* the time */
extern double omp_get_wtime(void) __attribute__((__nothrow__));
extern double omp_get_wtick(void) __attribute__((__nothrow__));

/* other devices, of which there are none */
extern void omp_set_default_device(int) __attribute__((__nothrow__));
extern int omp_get_default_device(void) __attribute__((__nothrow__));
extern int omp_get_num_devices(void) __attribute__((__nothrow__));
extern int omp_get_device_num(void) __attribute__((__nothrow__));
extern int omp_is_initial_device(void) __attribute__((__nothrow__));
extern int omp_get_initial_device(void) __attribute__((__nothrow__));
extern void *omp_target_alloc(__SIZE_TYPE__, int) __attribute__((__nothrow__));
extern void omp_target_free(void *, int) __attribute__((__nothrow__));
extern int omp_target_is_present(const void *, int) __attribute__((__nothrow__));
extern int omp_target_is_accessible(const void *, __SIZE_TYPE__, int) __attribute__((__nothrow__));
extern int omp_target_memcpy(void *, const void *, __SIZE_TYPE__, __SIZE_TYPE__, __SIZE_TYPE__, int, int) __attribute__((__nothrow__));
extern int omp_target_memcpy_rect(void *, const void *, __SIZE_TYPE__, int, const __SIZE_TYPE__ *, const __SIZE_TYPE__ *, const __SIZE_TYPE__ *, const __SIZE_TYPE__ *, const __SIZE_TYPE__ *, int, int) __attribute__((__nothrow__));
extern int omp_target_memcpy_async(void *, const void *, __SIZE_TYPE__, __SIZE_TYPE__, __SIZE_TYPE__, int, int, int, omp_depend_t *) __attribute__((__nothrow__));
extern int omp_target_memcpy_rect_async(void *, const void *, __SIZE_TYPE__, int, const __SIZE_TYPE__ *, const __SIZE_TYPE__ *, const __SIZE_TYPE__ *, const __SIZE_TYPE__ *, const __SIZE_TYPE__ *, int, int, int, omp_depend_t *) __attribute__((__nothrow__));
extern int omp_target_associate_ptr(const void *, const void *, __SIZE_TYPE__, __SIZE_TYPE__, int) __attribute__((__nothrow__));
extern int omp_target_disassociate_ptr(const void *, int) __attribute__((__nothrow__));
extern void *omp_get_mapped_ptr(const void *, int) __attribute__((__nothrow__));
extern int omp_get_device_from_uid(const char *) __attribute__((__nothrow__));
extern const char *omp_get_uid_from_device(int) __attribute__((__nothrow__));
extern int omp_get_num_interop_properties(const omp_interop_t) __attribute__((__nothrow__));
extern omp_intptr_t omp_get_interop_int(const omp_interop_t, omp_interop_property_t, omp_interop_rc_t *) __attribute__((__nothrow__));
extern void *omp_get_interop_ptr(const omp_interop_t, omp_interop_property_t, omp_interop_rc_t *) __attribute__((__nothrow__));
extern const char *omp_get_interop_str(const omp_interop_t, omp_interop_property_t, omp_interop_rc_t *) __attribute__((__nothrow__));
extern const char *omp_get_interop_name(const omp_interop_t, omp_interop_property_t) __attribute__((__nothrow__));
extern const char *omp_get_interop_type_desc(const omp_interop_t, omp_interop_property_t) __attribute__((__nothrow__));
extern const char *omp_get_interop_rc_desc(const omp_interop_t, omp_interop_rc_t) __attribute__((__nothrow__));
extern int omp_pause_resource(omp_pause_resource_t, int) __attribute__((__nothrow__));
extern int omp_pause_resource_all(omp_pause_resource_t) __attribute__((__nothrow__));
extern void omp_display_env(int) __attribute__((__nothrow__));

/* memory */
extern omp_allocator_handle_t omp_init_allocator(omp_memspace_handle_t, int, const omp_alloctrait_t *) __attribute__((__nothrow__));
extern void omp_destroy_allocator(omp_allocator_handle_t) __attribute__((__nothrow__));
extern void omp_set_default_allocator(omp_allocator_handle_t) __attribute__((__nothrow__));
extern omp_allocator_handle_t omp_get_default_allocator(void) __attribute__((__nothrow__));
extern void omp_free(void *, omp_allocator_handle_t) __attribute__((__nothrow__));
extern void *omp_alloc(__SIZE_TYPE__, omp_allocator_handle_t) __attribute__((__nothrow__, __malloc__, __alloc_size__(1)));
extern void *omp_aligned_alloc(__SIZE_TYPE__, __SIZE_TYPE__, omp_allocator_handle_t) __attribute__((__nothrow__, __malloc__, __alloc_size__(2), __alloc_align__(1)));
extern void *omp_calloc(__SIZE_TYPE__, __SIZE_TYPE__, omp_allocator_handle_t) __attribute__((__nothrow__, __malloc__, __alloc_size__(1, 2)));
extern void *omp_aligned_calloc(__SIZE_TYPE__, __SIZE_TYPE__, __SIZE_TYPE__, omp_allocator_handle_t) __attribute__((__nothrow__, __malloc__, __alloc_size__(2, 3), __alloc_align__(1)));
extern void *omp_realloc(void *, __SIZE_TYPE__, omp_allocator_handle_t, omp_allocator_handle_t) __attribute__((__nothrow__, __alloc_size__(2)));

#ifdef __cplusplus
}
#endif
#endif
