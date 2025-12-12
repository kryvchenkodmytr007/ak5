
#define pr_fmt(fmt) "hello2_ctrl: " fmt

#include <linux/init.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/errno.h>
#include "hello1.h" 

MODULE_LICENSE("GPL");
MODULE_AUTHOR("IO-32 Kryvcchenko Dmytro");
MODULE_DESCRIPTION("Control module that uses hello1 service");

static char *name = "world";
module_param(name, charp, 0444);
MODULE_PARM_DESC(name, "Name string to display in logs.");

static unsigned int howmany = 1;
module_param(howmany, uint, 0444);
MODULE_PARM_DESC(howmany, "Repetition count for the hello message (default: 1)");

static int __init hello2_init(void)
{
    int i;

    pr_info("Control module starting up...\n");

    if (howmany > 10) {
      
        pr_err("Parameter 'howmany' (%u) exceeds limit 10. Stop.\n", howmany);
        return -EINVAL;
    }

    if (howmany == 0 || (howmany >= 5 && howmany <= 10)) {
        
        pr_warn("Warning: 'howmany' (%u) is in a special range. Proceeding.\n", howmany);
    }

    for (i = 0; i < howmany; i++) {
        print_hello(name, i + 1);
    }

    return 0;
}

static void __exit hello2_exit(void)
{
   
    pr_info("Control module finished execution.\n");
}

module_init(hello2_init);
module_exit(hello2_exit);
