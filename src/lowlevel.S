// SPDX-License-Identifier: MPL-2.0
/*
 *	xueziloader
 *	src/lowlevel.S
 *	Copyright (C) 2026 Yao Zi <me@ziyao.cc>
 */

#include <addrmap.h>
#include <addrspace.h>
#include <csr.h>

	.global		exception_handler
	.p2align	12
exception_handler:
	nop
	b		exception_handler

	.global		jump_to_next
jump_to_next:
	move		$s0,		$a0

	/* Unlock S-Cache */
	li.d		$t0,		TO_UNCACHED(ADDR_SCACHE)
	st.d		$zero,		$t0,		0x40
	st.d		$zero,		$t0,		0x0

	/*
	 * Turn off MMU, make instruction fetch cached but load/store
	 * uncached
	 */
	li.w		$t0,		CSR_CRMD_DATF_MASK	| \
					CSR_CRMD_DATM_MASK	| \
					CSR_CRMD_DA		| \
					CSR_CRMD_PG
	li.w		$t1,		(1 << CSR_CRMD_DATF_SHIFT)	| \
					CSR_CRMD_DA
	csrxchg		$t1,		$t0,		LOONGARCH_CSR_CRMD

	jr		$s0
