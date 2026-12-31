#include <linux/printk.h>
#include <linux/proc_fs.h>
#include <linux/sched.h>
#include <linux/pid.h>
#include <linux/rcupdate.h>
#include "proc_spy.h"


static struct proc_dir_entry *proc_entry;
static int saved_pid;

/*
В объявлении структуры struct proc_ops имена параметров опущены (struct file *, char __user *, ...) 
— в C в прототипах указателей на функции разрешено указывать только типы. 
А при реализации своей функции demo_read ты указываешь и типы, 
и имена переменных, через которые потом обращаешься к переданным ядром значениям.
*/
static ssize_t proc_fread(struct file *file, char __user *ubuf, size_t count, loff_t *ppos) {
    int *pid_ptr = pde_data(file_inode(file)); // Достаем из file->inode->i_private положенный при создании target_pid
    int pid_val = *pid_ptr; // ЧИТАЕМ ЗНАЧЕНИЕ ПО УКАЗАТЕЛЮ НА АДРЕС В СТЕКЕ my_module_init (insmod), КОТОРЫЙ К ЭТОМУ МОМЕНТУ УЖЕ НЕ СУЩЕСТВУЕТ
    /*
    if (!pid_ptr)
        return -EINVAL;
    int pid_val = *pid_ptr; 
    if (pid_val <= 0 || pid_val >= PID_MAX_LIMIT) {
        pr_info("%d\n", pid_val);
        return -EINVAL;
    }
    */
    char kbuf[128];
    rcu_read_lock(); // Пока хотя бы один читатель находится внутри rcu_read_lock() ... rcu_read_unlock(), ядро гарантированно откладывает физическое освобождение памяти (free) c_task чтобы она не исчезла пока мы ее парсим
    struct task_struct *c_task = pid_task(find_vpid(pid_val), PIDTYPE_PID);
    if (!c_task) {
        rcu_read_unlock();
        return -ESRCH;
    }
    unsigned long vm_maps = c_task->mm ? c_task->mm->total_vm : 0; // Если c_task->mm существует (не NULL) то vm_maps = c_task->mm->total_vm, если нет то vm_maps = 0 (:0)
    int len = snprintf(kbuf, sizeof(kbuf), "PID: %d, Command: %s, State: %u, Total_vm: %lu\n",
        pid_val, c_task->comm, c_task->__state, vm_maps);
    rcu_read_unlock();
    return simple_read_from_buffer(ubuf, count, ppos, kbuf, len);
}

static const struct proc_ops proc_fops = {
    .proc_read = proc_fread,
};

int proc_info(int target_pid) {
    //saved_pid = target_pid; // чтобы не было висячего указателя на стек
    proc_entry = proc_create_data(PROC_FNAME, 0644, NULL, &proc_fops, &target_pid); // Кладем указатель на !!target_pid!! в struct inode -> i_private моего файла
    if (!proc_entry)
        return -ENOMEM;
    return 0;
}

int proc_rm(void) {
    if (!proc_entry)
        return -ENOMEM;
    proc_remove(proc_entry);
    return 0;
}
