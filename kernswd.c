#include "kernswd.h"
#include <linux/of.h>
#include <linux/of_device.h>

static int 
kernswd_probe(struct platform_device* pdev)
{
    return 0;
}

static int
kernswd_remove(struct platform_device* pdev)
{
    return 0;
}

static const struct of_device_id kernswd_of_match_table[] = {
    { "nakada,kernswd" },
    { },
};
MODULE_DEVICE_TABLE(of, kernswd_of_match_table)

static struct platform_driver kernswd_drv = {
    .driver = {
        .name = KERNSWD_DRIVER_NAME,
        .of_match_table = kernswd_of_match_table
    },
    .probe = kernswd_probe,
    .remove = kernswd_remove,
};

static int __init kernswd_init(void)
{
    printk(KERN_INFO "Welcome to kernswd driver");
    return 0;
}

static void __exit kernswd_exit(void)
{
    printk(KERN_INFO "Bye to kernswd driver");
}

module_init(kernswd_init);
module_exit(kernswd_exit);

MODULE_AUTHOR("Nakada Tokumei <nakada_tokumei@protonmail.com>");
MODULE_LICENSE("MIT");
