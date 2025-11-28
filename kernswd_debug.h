#ifndef __KERNSWD_DEBUG_H
#define __KERNSWD_DEBUG_H

#include <linux/printk.h>

#define SWD_LOG(...) printk(KERN_INFO "KERNSWD::-> [INFO] " __VA_ARGS__)
#define SWD_WARN(...) printk(KERN_WARNING "KERNSWD::-> [WARN] " __VA_ARGS__)
#define SWD_ERR(...) printk(KERN_ERR "KERNSWD::-> [ERR] " __VA_ARGS__)

#if !defined(USE_KERNSWD_DEBUG)
#define SWD_DBG(...)
#else
#define SWD_DBG(...) printk(KERN_INFO "KERNSWD::-> [DBG] " __VA_ARGS__)
#endif

#endif