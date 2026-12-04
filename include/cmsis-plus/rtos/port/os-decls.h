/*
 * os-decls.h - the C++ half of the POSIX port contract.
 *
 * This file is part of the µOS++ project (https://micro-os-plus.github.io/).
 * Copyright (c) 2016-2025 Liviu Ionescu. All rights reserved.
 * Copyright (c) 2026 Dan. All rights reserved.
 *
 * Permission to use, copy, modify, and/or distribute this software
 * for any purpose is hereby granted, under the terms of the MIT license.
 *
 * This port does NOT link micro-os-plus::port-smp-decls, and that target's
 * own README says why: the shared copy is written for ports whose state types
 * are integers and whose thread context is a bare stack pointer. Neither is
 * true here -- the interrupt state is a signal-mask bit, the scheduler state
 * is a bool, and the context carries a ucontext. The SMP declarations the
 * kernel actually reads (lock_state[], _smp_klock, _port_ctx_pending[]) are
 * reproduced below with the same names, the same types and the same
 * volatility, so the kernel cannot tell the two apart.
 */

#ifndef CMSIS_PLUS_RTOS_PORT_OS_DECLS_H_
#define CMSIS_PLUS_RTOS_PORT_OS_DECLS_H_

#if defined(OS_USE_OS_APP_CONFIG_H)
#include <cmsis-plus/os-app-config.h>
#endif

#include <cmsis-plus/rtos/port/os-c-decls.h>

#if !defined(OS_NCPU)
#define OS_NCPU (1)
#endif

#if !defined(OS_INTEGER_SYSTICK_FREQUENCY_HZ)
#define OS_INTEGER_SYSTICK_FREQUENCY_HZ (1000)
#endif

/*
 * Host stacks are large because a signal frame lands on them.
 *
 * Preemption here is a signal delivered on the running thread's own stack --
 * deliberately, with no SA_ONSTACK, so that the whole signal frame migrates
 * with the thread when another CPU resumes it (see host_cpu.cpp). That frame
 * is several kilobytes of ucontext plus the FPU state, so upstream's 32 KiB
 * minimum is kept rather than the 2 KiB the ARM ports use.
 */
#if !defined(OS_INTEGER_RTOS_MIN_STACK_SIZE_BYTES)
#define OS_INTEGER_RTOS_MIN_STACK_SIZE_BYTES (32 * 1024)
#endif

#if !defined(OS_INTEGER_RTOS_DEFAULT_STACK_SIZE_BYTES)
#define OS_INTEGER_RTOS_DEFAULT_STACK_SIZE_BYTES \
  (2 * OS_INTEGER_RTOS_MIN_STACK_SIZE_BYTES)
#endif

#if !defined(OS_INTEGER_RTOS_MAIN_STACK_SIZE_BYTES)
#define OS_INTEGER_RTOS_MAIN_STACK_SIZE_BYTES \
  (OS_INTEGER_RTOS_DEFAULT_STACK_SIZE_BYTES)
#endif

#if !defined(OS_INTEGER_RTOS_IDLE_STACK_SIZE_BYTES)
#define OS_INTEGER_RTOS_IDLE_STACK_SIZE_BYTES \
  (OS_INTEGER_RTOS_DEFAULT_STACK_SIZE_BYTES)
#endif

#if !defined(OS_INTEGER_RTOS_STACK_FILL_MAGIC)
#define OS_INTEGER_RTOS_STACK_FILL_MAGIC (0xEFBEADDEEFBEADDEULL)
#endif

/* Kept identical to the ARM ports so the same code reads on both. */
#if !defined(SMP_NO_OWNER)
#define SMP_NO_OWNER (0xFFFFFFFFu)
#endif

#ifdef __cplusplus

#include <signal.h>

#include <cstdint>
#include <cstddef>

#pragma GCC diagnostic push

#if defined(__clang__)
#pragma clang diagnostic ignored "-Wc++98-compat"
#pragma clang diagnostic ignored "-Wc++98-compat-pedantic"
#pragma clang diagnostic ignored "-Wreserved-identifier"
#endif

namespace os
{
  namespace rtos
  {
    namespace port
    {

      namespace stack
      {
        using element_t = os_port_thread_stack_element_t;

        using allocation_element_t = os_port_thread_stack_allocation_element_t;

        constexpr std::size_t min_size_bytes
            = OS_INTEGER_RTOS_MIN_STACK_SIZE_BYTES;

        constexpr std::size_t default_size_bytes
            = OS_INTEGER_RTOS_DEFAULT_STACK_SIZE_BYTES;

        constexpr element_t magic = OS_INTEGER_RTOS_STACK_FILL_MAGIC;
      } /* namespace stack */

      namespace interrupts
      {
        using state_t = os_port_irq_state_t;

        namespace state
        {
          constexpr state_t init = false;
        } /* namespace state */

        /* The signals this port treats as interrupts: the per-CPU tick and
         * the IPI. Blocking them IS masking interrupts on this CPU. */
        extern sigset_t irq_set;

        /* Per-CPU handler-mode flag. AArch64 has the same array for the same
         * reason: there are no banked modes to ask. */
        extern "C" volatile bool _in_isr[OS_NCPU];

        /* The Arm CMSIS RTOS validator's host shim raises its "interrupt" with
         * kill(SIGUSR1) and increments this around the handler. The port has
         * no banked mode to ask either, so a non-zero value also means handler
         * mode (see in_handler_mode()). Defined in src/rtos/os-core.cpp. */
        extern "C" volatile uint32_t signal_nesting;
      } /* namespace interrupts */

      namespace scheduler
      {
        using state_t = os_port_scheduler_state_t;

        namespace state
        {
          constexpr state_t locked = true;
          constexpr state_t unlocked = false;
          constexpr state_t init = unlocked;
        } /* namespace state */

        extern volatile state_t lock_state[OS_NCPU];

        /* Byte-for-byte the ARM ports' recursive kernel lock (lock word,
         * owner CPU, nesting depth). The ARM timer leaf lock (smp_tlock_t,
         * port_tmr_lock/unlock) is deliberately NOT carried here: it exists
         * for a kernel timer back-end that takes it, and this port's timers
         * are POSIX timers driven through host_cpu, so it would be dead. */
        struct smp_klock_t
        {
          volatile uint32_t lock;
          volatile uint32_t owner;
          volatile uint32_t depth;
        };

        extern smp_klock_t _smp_klock;
        extern volatile unsigned _port_ctx_pending[OS_NCPU];
      } /* namespace scheduler */

      namespace clock
      {
        /* How the per-CPU tick is made. Linux: a timer_create() timer per
         * CPU thread (SIGEV_THREAD_ID) and real-time signals. Elsewhere
         * (macOS has neither), or on Linux with OS_USE_POSIX_TICK_THREAD
         * defined, to exercise that path where it can be tested: a tick
         * thread and ordinary signals (host_cpu.cpp). */
#if defined(__linux__) && !defined(OS_USE_POSIX_TICK_THREAD)
#define OS_POSIX_HAS_THREAD_TIMERS 1
#endif

        /* Not SIGALRM. ITIMER_REAL and SIGALRM are process-wide; on Linux
         * this port gives every CPU its own timer_create() timer, and a
         * real-time signal because those queue rather than coalesce. macOS
         * has neither: a tick thread signals each CPU (host_cpu.cpp).
         *
         * Functions, not constants: glibc's SIGRTMIN expands to a call to
         * __libc_current_sigrtmin(), so it is not a constant expression. */
        inline int
        signal_number (void)
        {
#if defined(OS_POSIX_HAS_THREAD_TIMERS)
          return SIGRTMIN;
#else
          /* macOS has no real-time signals: an ordinary one, not used by
           * the tests (the CMSIS RTOS validator's shim takes SIGUSR1 and
           * SIGALRM). A pending ordinary signal absorbs the next one; the
           * tick counts what it owes (host_cpu.cpp). */
          return SIGUSR2;
#endif
        }

        inline int
        ipi_signal_number (void)
        {
#if defined(OS_POSIX_HAS_THREAD_TIMERS)
          return SIGRTMIN + 1;
#else
          /* Only ever sent with pthread_kill(); no ITIMER_VIRTUAL is used,
           * so the name is all it shares with that timer. An IPI absorbed
           * by a pending one loses nothing: both only ask to reschedule. */
          return SIGVTALRM;
#endif
        }
      } /* namespace clock */

      using thread_context_t = os_port_thread_context_t;

    } /* namespace port */
  } /* namespace rtos */
} /* namespace os */

#pragma GCC diagnostic pop

#endif /* __cplusplus */

#endif /* CMSIS_PLUS_RTOS_PORT_OS_DECLS_H_ */
