#ifndef _LINUX_PRIME_KSU_HOOKS_H
#define _LINUX_PRIME_KSU_HOOKS_H
#include <linux/types.h>
#include <linux/key.h>
#include <linux/compiler.h>
struct cred;
struct file;
struct filename;
int ksu_task_fix_setuid(struct cred *, const struct cred *, int);
int ksu_key_permission(key_ref_t, const struct cred *, unsigned);
int ksu_mount_hide_file_permission(struct file *, int);
int ksu_handle_execveat(int *, struct filename **, void *, void *, int *);
int ksu_handle_faccessat(int *, const char __user **, int *, int *);
int ksu_handle_stat(int *, const char __user **, int *);
int ksu_handle_sys_reboot(int, int, unsigned int, void __user **);
int ksu_handle_vfs_read(struct file **, char __user **, size_t *, loff_t **);
void ksu_handle_vfs_fstat(int, loff_t *);
extern bool ksu_vfs_read_hook;
int ksu_install_su_fd(void);
#endif
