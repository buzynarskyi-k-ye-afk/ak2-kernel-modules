// SPDX-License-Identifier: GPL-2.0 OR BSD-4-Clause
/*
 * Copyright (c) 2017, GlobalLogic Ukraine LLC
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *    This product includes software developed by the GlobalLogic.
 * 4. Neither the name of the GlobalLogic nor the
 *    names of its contributors may be used to endorse or promote products
 *    derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY GLOBALLOGIC UKRAINE LLC ``AS IS`` AND ANY
 * EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL GLOBALLOGIC UKRAINE LLC BE LIABLE FOR ANY
 * DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include <linux/init.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/printk.h>
#include <linux/types.h>
#include <linux/list.h>
#include <linux/ktime.h>
#include <linux/slab.h>
#include <linux/bug.h>

MODULE_AUTHOR("Kyrylo Buzynarskyi");
MODULE_DESCRIPTION("Hello, world in Linux Kernel Training: debugging");
MODULE_LICENSE("Dual BSD/GPL");

/*
 * How many times "Hello, world!" is printed.
 * 0444: the value can be read in /sys/module/hello/parameters/howmany
 */
static uint howmany = 1;
module_param(howmany, uint, 0444);
MODULE_PARM_DESC(howmany, "How many times to print 'Hello, world!' (default 1, max 10)");

/*
 * Number of the greeting for which we pretend that kmalloc() returned NULL.
 * It is reached only when howmany >= 5.
 */
#define FAIL_ON_GREETING 5

/* One list element: the time when the greeting was printed */
struct hello_event {
	struct list_head list;
	ktime_t time;
};

/* Head of the list of printed greetings */
static LIST_HEAD(hello_list);

static int __init hello_init(void)
{
	struct hello_event *ev;
	uint i;

	/* Invalid value: BUG (Oops) instead of returning -EINVAL */
	BUG_ON(howmany > 10);

	if (howmany == 0 || (howmany >= 5 && howmany <= 10))
		printk(KERN_WARNING "hello: howmany = %u, continuing anyway\n",
		       howmany);

	for (i = 0; i < howmany; i++) {
		/*
		 * Forced error: for the 5th greeting act as if kmalloc()
		 * returned NULL. The pointer is not checked on purpose, so
		 * writing ev->time causes a NULL pointer dereference (Oops).
		 */
		if (i + 1 == FAIL_ON_GREETING)
			ev = NULL;
		else
			ev = kmalloc(sizeof(*ev), GFP_KERNEL);

		ev->time = ktime_get();
		list_add_tail(&ev->list, &hello_list);

		printk(KERN_EMERG "Hello, world!\n");
	}

	return 0;
}

static void __exit hello_exit(void)
{
	struct hello_event *ev, *tmp;

	/* Print the time of every greeting and free the list */
	list_for_each_entry_safe(ev, tmp, &hello_list, list) {
		printk(KERN_EMERG "Time: %lld ns\n", ktime_to_ns(ev->time));
		list_del(&ev->list);
		kfree(ev);
	}
}

module_init(hello_init);
module_exit(hello_exit);
