#include "kernswd_core.h"
#include <linux/of.h>
#include <linux/of_device.h>

#define USE_KERNSWD_DEBUG
#include "kernswd_debug.h"

static int
kernswd_gpio_init(struct kernswd_dev* dev)
{
    int ret = 0;

    dev->clk = devm_gpiod_get(
        dev->dev,
        "clk",
        GPIOD_OUT_LOW
    );
    if (IS_ERR(dev->clk))
    {
        ret = PTR_ERR(dev->clk);
        SWD_ERR("Failed to get clk gpio : [%d]", ret);
        return ret;
    }

    dev->io = devm_gpiod_get(
        dev->dev,
        "io",
        GPIOD_OUT_HIGH
    );
    if (IS_ERR(dev->io))
    {
        ret = PTR_ERR(dev->io);
        SWD_ERR("Failed to get io gpio : [%d]", ret);
        return ret;
    }

    return ret;
}

static int 
kernswd_probe(struct platform_device* pdev)
{
    int ret = 0;
    struct device* dev = &pdev->dev;
    struct kernswd_dev* swd_dev = NULL;

    swd_dev = devm_kzalloc(dev, sizeof(*swd_dev), GFP_KERNEL);
    if (!swd_dev)
        return -ENOMEM;

    swd_dev->dev = dev;

    ret = kernswd_gpio_init(swd_dev);
    if (ret)
    {
        SWD_ERR("Failed to init GPIO : [%d]", ret);
    }

    platform_set_drvdata(pdev, swd_dev);

    return ret;
}

static int
kernswd_remove(struct platform_device* pdev)
{
    struct kernswd_dev* swd_dev = platform_get_drvdata(pdev);
    if (swd_dev)
        devm_kfree(swd_dev);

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
    int ret;

    printk(KERN_INFO "Welcome to kernswd driver");

    ret = platform_device_register(&kernswd_drv);
    return ret;
}

static void __exit kernswd_exit(void)
{
    printk(KERN_INFO "Bye to kernswd driver");
    
    ret = platform_device_unregister(&kernswd_drv);
}

module_init(kernswd_init);
module_exit(kernswd_exit);

MODULE_AUTHOR("Nakada Tokumei <nakada_tokumei@protonmail.com>");
MODULE_LICENSE("MIT");
