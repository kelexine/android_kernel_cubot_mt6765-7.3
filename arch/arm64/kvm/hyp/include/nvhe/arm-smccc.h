/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef __ARM64_KVM_HYP_NVHE_ARM_SMCCC_H__
#define __ARM64_KVM_HYP_NVHE_ARM_SMCCC_H__

#include <asm/kvm_hyp.h>
#include <asm/kvm_hypevents.h>

#include <linux/arm-smccc.h>

/*
 * arm_smccc_1_1_smc() assumes the firmware implements SMCCC >= v1.1 and so
 * preserves x4-x17 across the SMC. SMCCC v1.0 firmware (e.g. some MediaTek
 * ATF builds) may clobber them, and the compiler is free to keep live values
 * there (e.g. a symbol address hoisted for the trace_hyp_enter() check),
 * which turns into a bogus access at EL2. Declare x4-x17 clobbered so this
 * works with either version. Callers must use at most four SMC arguments:
 * x4-x7 are not available as inputs (the build breaks otherwise).
 */
#define __hyp_arm_smccc_1_1(inst, ...)					\
	do {								\
		register unsigned long r0 asm("r0");			\
		register unsigned long r1 asm("r1");			\
		register unsigned long r2 asm("r2");			\
		register unsigned long r3 asm("r3");			\
		CONCATENATE(__declare_arg_,				\
			    COUNT_ARGS(__VA_ARGS__))(__VA_ARGS__);	\
		asm volatile(inst "\n" :				\
			     "=r" (r0), "=r" (r1), "=r" (r2), "=r" (r3)	\
			     : CONCATENATE(__constraint_read_,		\
					   COUNT_ARGS(__VA_ARGS__))	\
			     : "memory", "x4", "x5", "x6", "x7", "x8",	\
			       "x9", "x10", "x11", "x12", "x13", "x14",	\
			       "x15", "x16", "x17");			\
		if (___res)						\
			*___res = (typeof(*___res)){r0, r1, r2, r3};	\
	} while (0)

#define hyp_smccc_1_1_smc(...)					\
	do {							\
		__pkvm_mask_serror();				\
		trace_hyp_exit(NULL, HYP_REASON_SMC);		\
		__hyp_arm_smccc_1_1(SMCCC_SMC_INST, __VA_ARGS__);\
		trace_hyp_enter(NULL, HYP_REASON_SMC);		\
		__pkvm_unmask_serror();				\
	} while (0)

#define hyp_smccc_1_2_smc(...)					\
	do {							\
		__pkvm_mask_serror();				\
		trace_hyp_exit(NULL, HYP_REASON_SMC);		\
		arm_smccc_1_2_smc(__VA_ARGS__);			\
		trace_hyp_enter(NULL, HYP_REASON_SMC);		\
		__pkvm_unmask_serror();				\
	} while (0)

/* Function form of hyp_smccc_1_2_smc(), for use as a pKVM module callback. */
static inline void nvhe_arm_smccc_1_2_smc(struct arm_smccc_1_2_regs *args,
					  struct arm_smccc_1_2_regs *regs)
{
	hyp_smccc_1_2_smc(args, regs);
}

#endif /* __ARM64_KVM_HYP_NVHE_ARM_SMCCC_H__ */
