#include <linux/errno.h>
#include <linux/fdtable.h>
#include <linux/fs_struct.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/kthread.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/nsproxy.h>
#include <linux/sched.h>
#include <linux/types.h>

// thread values
static struct task_struct *thread_task;

int thread_fn(void *data) {
  struct dentry *cur;

  printk(KERN_INFO "current->fs=0x%p\n"
                   "current->files=0x%p\n"
                   "current->nsproxy->mnt_ns=0x%p\n",
         current->fs, current->files, current->nsproxy->mnt_ns);

  printk(KERN_INFO "current->fs->pwd.dentry=0x%p\n"
                   "current->fs->root.dentry=0x%p\n",
         current->fs->pwd.dentry, current->fs->root.dentry);

  if (current->fs->pwd.dentry == current->fs->root.dentry) {
    printk(KERN_INFO "pwd/root string: %s\n",
           current->fs->pwd.dentry->d_name.name);
  } else {
    printk(KERN_INFO "pwd string: %s\n", current->fs->pwd.dentry->d_name.name);
    printk(KERN_INFO "root string: %s\n",
           current->fs->root.dentry->d_name.name);
  }

  printk(KERN_INFO "Traversing the child directory entries...\n");

  list_for_each_entry(cur, &current->fs->root.dentry->d_subdirs, d_child) {
    if (!list_empty(&cur->d_subdirs))
      printk(KERN_INFO "%s\n", cur->d_name.name);
  }

  do {
    set_current_state(TASK_INTERRUPTIBLE);
    schedule();
  } while (!kthread_should_stop());

  printk(KERN_INFO "kthread terminated\n");
  return 0;
}

/* init function - logs that initialization happened, returns success */
static int __init m_init(void) {
  thread_task = NULL;
  thread_task = kthread_run(thread_fn, NULL, "thread_fn()");

  if (!thread_task) {
    printk(KERN_ERR "monitor module could not be loaded\n");
    return -EAGAIN;
  }

  printk(KERN_INFO "monitor module is being loaded\n");
  return 0;
}

/* exit function - logs that the module is being removed */
static void __exit m_exit(void) {
  kthread_stop(thread_task);

  printk(KERN_INFO "monitor module is being unloaded\n");
}

module_init(m_init);
module_exit(m_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Jonathan Rodriguez Gomez <j.rodriguezgomez@wustl.edu>");
MODULE_DESCRIPTION("Studio 15: VFS");
