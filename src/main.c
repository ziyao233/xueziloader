// SPDX-License-Identifier: MPL-2.0
/*
 *	xueziloader
 *	src/main.c
 *	Copyright (C) 2026 Yao Zi <me@ziyao.cc>
 */

#include <addrspace.h>
#include <barrier.h>
#include <board.h>
#include <csr.h>
#include <platform.h>
#include <stdio.h>
#include <stddef.h>
#include <string.h>

void exception_handler(void);

static void
setup_exception_handler(void)
{
	csr_write(exception_handler, LOONGARCH_CSR_EENTRY);
	csr_write(TO_PHYS((uint64_t)exception_handler),
		  LOONGARCH_CSR_TLBRENTRY);
}

void jump_to_next(unsigned long addr);
static void
relocate_and_jump_payload(void)
{
	extern char __data_start, __data_end, __text_start, __text_end;

	size_t data_size = &__data_end - &__data_start;
	size_t text_size = &__text_end - &__text_end;

	size_t payload_size = FLASH_SIZE - data_size - text_size;
	void *from = (void *)&__text_end + data_size;
	void *to = (void *)TO_CACHED(PAYLOAD_ADDR);

	printf("Relocating %lu bytes payload from %p to %p\n",
	       payload_size, from, to);
	memcpy(to, from, payload_size);

	printf("Branching to 0x%lx\n", PAYLOAD_ADDR);
	jump_to_next(PAYLOAD_ADDR);
}

void
main(void)
{
	puts("\nHello xueziloader");

	setup_exception_handler();

	platform_late_init();

	relocate_and_jump_payload();

	/* Should not reach here */
	while (1) ;
}
