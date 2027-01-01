/* <openacc.h>: the functions of OpenACC that a program can call. The names and types are those of the OpenACC 2.6 specification, and the values are what GCC's
   libgomp takes. */
#ifndef __NPKCEE_OPENACC_H
#define __NPKCEE_OPENACC_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum acc_device_t {
    acc_device_current = -1, acc_device_none = 0, acc_device_default = 1, acc_device_host = 2, acc_device_not_host = 4, acc_device_nvidia = 5, acc_device_radeon = 8
} acc_device_t;
typedef enum acc_async_t { acc_async_sync = -2, acc_async_noval = -1 } acc_async_t;
typedef enum acc_device_property_t {
    acc_property_memory = 1, acc_property_free_memory = 2, acc_property_name = 0x10001, acc_property_vendor = 0x10002, acc_property_driver = 0x10003
} acc_device_property_t;

#define __ACC __attribute__((__nothrow__))

/* devices */
int acc_get_num_devices(acc_device_t) __ACC;
void acc_set_device_type(acc_device_t) __ACC;
acc_device_t acc_get_device_type(void) __ACC;
void acc_set_device_num(int, acc_device_t) __ACC;
int acc_get_device_num(acc_device_t) __ACC;
size_t acc_get_property(int, acc_device_t, acc_device_property_t) __ACC;
const char *acc_get_property_string(int, acc_device_t, acc_device_property_t) __ACC;
void acc_init(acc_device_t) __ACC;
void acc_shutdown(acc_device_t) __ACC;
int acc_on_device(acc_device_t) __ACC;

/* what's done at the same time */
int acc_async_test(int) __ACC;
int acc_async_test_all(void) __ACC;
void acc_wait(int) __ACC;
void acc_async_wait(int) __ACC;
void acc_wait_async(int, int) __ACC;
void acc_wait_all(void) __ACC;
void acc_async_wait_all(void) __ACC;
void acc_wait_all_async(int) __ACC;

/* data */
void *acc_malloc(size_t) __ACC;
void acc_free(void *) __ACC;
void *acc_copyin(void *, size_t) __ACC;
void *acc_present_or_copyin(void *, size_t) __ACC;
void *acc_pcopyin(void *, size_t) __ACC;
void acc_copyin_async(void *, size_t, int) __ACC;
void *acc_create(void *, size_t) __ACC;
void *acc_present_or_create(void *, size_t) __ACC;
void *acc_pcreate(void *, size_t) __ACC;
void acc_create_async(void *, size_t, int) __ACC;
void acc_copyout(void *, size_t) __ACC;
void acc_copyout_async(void *, size_t, int) __ACC;
void acc_copyout_finalize(void *, size_t) __ACC;
void acc_copyout_finalize_async(void *, size_t, int) __ACC;
void acc_delete(void *, size_t) __ACC;
void acc_delete_async(void *, size_t, int) __ACC;
void acc_delete_finalize(void *, size_t) __ACC;
void acc_delete_finalize_async(void *, size_t, int) __ACC;
void acc_update_device(void *, size_t) __ACC;
void acc_update_device_async(void *, size_t, int) __ACC;
void acc_update_self(void *, size_t) __ACC;
void acc_update_self_async(void *, size_t, int) __ACC;
void acc_map_data(void *, void *, size_t) __ACC;
void acc_unmap_data(void *) __ACC;
void *acc_deviceptr(void *) __ACC;
void *acc_hostptr(void *) __ACC;
int acc_is_present(void *, size_t) __ACC;
void acc_memcpy_to_device(void *, void *, size_t) __ACC;
void acc_memcpy_to_device_async(void *, void *, size_t, int) __ACC;
void acc_memcpy_from_device(void *, void *, size_t) __ACC;
void acc_memcpy_from_device_async(void *, void *, size_t, int) __ACC;
void acc_memcpy_device(void *, void *, size_t) __ACC;
void acc_memcpy_device_async(void *, void *, size_t, int) __ACC;
void acc_attach(void **) __ACC;
void acc_attach_async(void **, int) __ACC;
void acc_detach(void **) __ACC;
void acc_detach_async(void **, int) __ACC;
void acc_detach_finalize(void **) __ACC;
void acc_detach_finalize_async(void **, int) __ACC;

/* for one kind of device, which libgomp has as well */
void *acc_get_current_cuda_device(void) __ACC;
void *acc_get_current_cuda_context(void) __ACC;
void *acc_get_cuda_stream(int) __ACC;
int acc_set_cuda_stream(int, void *) __ACC;

#undef __ACC

#ifdef __cplusplus
}
#endif

#endif
