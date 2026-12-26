#include "common.h"

extern int g_libc_flag;

ASM_FUNC("asm/core", sys_reserved_a);

/* Asks the console to end the running program. */
ASM_FUNC("asm/core", _Exit);

ASM_FUNC("asm/core", sys_reserved_b);

/* Loads another program from disc and starts it. */
ASM_FUNC("asm/core", _LoadExecPS2);

/* Starts another program that is already in memory. */
ASM_FUNC("asm/core", _ExecPS2);

ASM_FUNC("asm/core", rfu_008_syscall);

ASM_FUNC("asm/core", rfu_009_syscall);

/* Registers a function to run on a bus interrupt from the IO processor. */
ASM_FUNC("asm/core", AddSbusIntcHandler);

/* Removes a bus interrupt function. */
ASM_FUNC("asm/core", RemoveSbusIntcHandler);

/* Sends an interrupt signal to the IO processor. */
ASM_FUNC("asm/core", Interrupt2Iop);

/* Sets the function that handles memory page-table misses. */
ASM_FUNC("asm/core", SetVTLBRefillHandler);

/* Sets the function that handles common CPU exceptions. */
ASM_FUNC("asm/core", SetVCommonHandler);

/* Sets the function that handles CPU interrupts. */
ASM_FUNC("asm/core", SetVInterruptHandler);

/* Registers a function to run on an interrupt. */
ASM_FUNC("asm/core", AddIntcHandler);

/* Registers a function to run on an interrupt (second version). */
ASM_FUNC("asm/core", AddIntcHandler2);

/* Removes an interrupt handler function. */
ASM_FUNC("asm/core", RemoveIntcHandler);

/* Registers a function to run when a data transfer (DMA) ends. */
ASM_FUNC("asm/core", AddDmacHandler);

/* Registers a function to run when a DMA ends (second version). */
ASM_FUNC("asm/core", AddDmacHandler2);

/* Removes a data transfer (DMA) handler function. */
ASM_FUNC("asm/core", RemoveDmacHandler);

/* Turns on an interrupt source. */
ASM_FUNC("asm/core", EnableIntc);

/* Turns off an interrupt source. */
ASM_FUNC("asm/core", DisableIntc);

/* Turns on a data transfer (DMA) channel interrupt. */
ASM_FUNC("asm/core", EnableDmac);

/* Turns off a data transfer (DMA) channel interrupt. */
ASM_FUNC("asm/core", DisableDmac);

/* Starts a timer alarm that calls a function later. */
ASM_FUNC("asm/core", SetAlarm);

/* Cancels a timer alarm. */
ASM_FUNC("asm/core", ReleaseAlarm);

/* Turns on an interrupt source (version for use inside interrupts). */
ASM_FUNC("asm/core", iEnableIntc);

/* Turns off an interrupt source (version for use inside interrupts). */
ASM_FUNC("asm/core", iDisableIntc);

/* Turns on a DMA channel interrupt (version for use inside interrupts). */
ASM_FUNC("asm/core", iEnableDmac);

/* Turns off a DMA channel interrupt (version for use inside interrupts). */
ASM_FUNC("asm/core", iDisableDmac);

/* Starts a timer alarm (version for use inside interrupts). */
ASM_FUNC("asm/core", iSetAlarm);

/* Cancels a timer alarm (version for use inside interrupts). */
ASM_FUNC("asm/core", iReleaseAlarm);

/* Makes a new thread. */
ASM_FUNC("asm/core", CreateThread);

/* Deletes a thread. */
ASM_FUNC("asm/core", DeleteThread);

/* Starts a thread running. */
ASM_FUNC("asm/core", StartThread);

/* Ends the current thread. */
ASM_FUNC("asm/core", ExitThread);

/* Ends the current thread and deletes it. */
ASM_FUNC("asm/core", ExitDeleteThread);

/* Stops another thread. */
ASM_FUNC("asm/core", TerminateThread);

/* Stops another thread (version for use inside interrupts). */
ASM_FUNC("asm/core", iTerminateThread);

/* Stops the system from switching between threads. */
ASM_FUNC("asm/core", DisableDispatchThread);

/* Lets the system switch between threads again. */
ASM_FUNC("asm/core", EnableDispatchThread);

/* Changes how important a thread is. */
ASM_FUNC("asm/core", ChangeThreadPriority);

/* Changes how important a thread is (version for use inside interrupts). */
ASM_FUNC("asm/core", iChangeThreadPriority);

/* Moves the next ready thread of a priority to the front. */
ASM_FUNC("asm/core", RotateThreadReadyQueue);

/* Moves the next ready thread of a priority to the front (version for use inside interrupts). */
ASM_FUNC("asm/core", iRotateThreadReadyQueue);

/* Wakes a thread that is waiting. */
ASM_FUNC("asm/core", ReleaseWaitThread);

/* Wakes a waiting thread (version for use inside interrupts). */
ASM_FUNC("asm/core", iReleaseWaitThread);

/* Gives the ID number of the current thread. */
ASM_FUNC("asm/core", GetThreadId);

/* Reads the state of a thread. */
ASM_FUNC("asm/core", ReferThreadStatus);

/* Reads the state of a thread (version for use inside interrupts). */
ASM_FUNC("asm/core", iReferThreadStatus);

/* Puts the current thread to sleep until it is woken. */
ASM_FUNC("asm/core", SleepThread);

/* Wakes a sleeping thread. */
ASM_FUNC("asm/core", WakeupThread);

/* Wakes a sleeping thread (version for use inside interrupts). */
ASM_FUNC("asm/core", iWakeupThread);

/* Cancels a pending wake-up request for a thread. */
ASM_FUNC("asm/core", CancelWakeupThread);

/* Cancels a pending wake-up request (version for use inside interrupts). */
ASM_FUNC("asm/core", iCancelWakeupThread);

/* Pauses a thread. */
ASM_FUNC("asm/core", SuspendThread);

/* Pauses a thread (version for use inside interrupts). */
ASM_FUNC("asm/core", iSuspendThread);

/* Lets a paused thread run again. */
ASM_FUNC("asm/core", ResumeThread);

/* Lets a paused thread run again (version for use inside interrupts). */
ASM_FUNC("asm/core", iResumeThread);

/* Waits for a thread to finish. */
ASM_FUNC("asm/core", JoinThread);

ASM_FUNC("asm/core", rfu_060_syscall);

ASM_FUNC("asm/core", rfu_061_syscall);

/* Gives the address where the program heap ends. */
ASM_FUNC("asm/core", EndOfHeap);

ASM_FUNC("asm/core", rfu_063_syscall);

/* Makes a new semaphore (a counter threads use to take turns). */
ASM_FUNC("asm/core", CreateSema);

/* Deletes a semaphore. */
ASM_FUNC("asm/core", DeleteSema);

/* Adds one to a semaphore, which can wake a waiting thread. */
ASM_FUNC("asm/core", SignalSema);

/* Adds one to a semaphore (version for use inside interrupts). */
ASM_FUNC("asm/core", iSignalSema);

/* Waits until a semaphore is available, then takes it. */
ASM_FUNC("asm/core", WaitSema);

/* Takes a semaphore only if it is free right now. */
ASM_FUNC("asm/core", PollSema);

/* Takes a semaphore only if it is free (version for use inside interrupts). */
ASM_FUNC("asm/core", iPollSema);

/* Reads the state of a semaphore. */
ASM_FUNC("asm/core", ReferSemaStatus);

/* Reads the state of a semaphore (version for use inside interrupts). */
ASM_FUNC("asm/core", iReferSemaStatus);

ASM_FUNC("asm/core", rfu_073_syscall);

/* Saves the console settings (language, time zone and so on). */
ASM_FUNC("asm/core", SetOsdConfigParam);

/* Reads the console settings (language, time zone and so on). */
ASM_FUNC("asm/core", GetOsdConfigParam);

/* Reads the horizontal screen settings. */
ASM_FUNC("asm/core", GetGsHParam);

/* Reads the vertical screen settings. */
ASM_FUNC("asm/core", GetGsVParam);

/* Sets the horizontal screen settings. */
ASM_FUNC("asm/core", SetGsHParam);

/* Sets the vertical screen settings. */
ASM_FUNC("asm/core", SetGsVParam);

/* Makes a new event flag. */
ASM_FUNC("asm/core", CreateEventFlag);

/* Deletes an event flag. */
ASM_FUNC("asm/core", DeleteEventFlag);

/* Sets event flag bits. */
ASM_FUNC("asm/core", SetEventFlag);

/* Sets event flag bits (version for use inside interrupts). */
ASM_FUNC("asm/core", iSetEventFlag);

/* Clears event flag bits. */
ASM_FUNC("asm/core", ClearEventFlag);

/* Waits until event flag bits are set. */
ASM_FUNC("asm/core", WaitEventFlag);

/* Checks event flag bits without waiting. */
ASM_FUNC("asm/core", PollEventFlag);

/* Checks event flag bits without waiting (version for use inside interrupts). */
ASM_FUNC("asm/core", iPollEventFlag);

/* Reads the state of an event flag. */
ASM_FUNC("asm/core", ReferEventFlagStatus);

ASM_FUNC("asm/core", rfu_089_syscall);

/* Reads the state of an event flag (version for use inside interrupts). */
ASM_FUNC("asm/core", iReferEventFlagStatus);

ASM_FUNC("asm/core", rfu_091_syscall);

/* Turns on an interrupt handler. */
ASM_FUNC("asm/core", EnableIntcHandler);

/* Turns on an interrupt handler (version for use inside interrupts). */
ASM_FUNC("asm/core", iEnableIntcHandler);

/* Turns off an interrupt handler. */
ASM_FUNC("asm/core", DisableIntcHandler);

/* Turns off an interrupt handler (version for use inside interrupts). */
ASM_FUNC("asm/core", iDisableIntcHandler);

/* Turns on a DMA handler. */
ASM_FUNC("asm/core", EnableDmacHandler);

/* Turns on a DMA handler (version for use inside interrupts). */
ASM_FUNC("asm/core", iEnableDmacHandler);

/* Turns off a DMA handler. */
ASM_FUNC("asm/core", DisableDmacHandler);

/* Turns off a DMA handler (version for use inside interrupts). */
ASM_FUNC("asm/core", iDisableDmacHandler);

/* Switches memory mapping to the cached kernel segment. */
ASM_FUNC("asm/core", KSeg0);

/* Turns on a CPU cache. */
ASM_FUNC("asm/core", EnableCache);

/* Turns off a CPU cache. */
ASM_FUNC("asm/core", DisableCache);

/* Reads a CPU control register. */
ASM_FUNC("asm/core", GetCop0);

/* Writes cache contents back to memory or clears them. */
ASM_FUNC("asm/core", FlushCache);

/* Changes the CPU configuration. */
ASM_FUNC("asm/core", CpuConfig);

/* Reads a CPU control register (version for use inside interrupts). */
ASM_FUNC("asm/core", iGetCop0);

/* Flushes the CPU cache (version for use inside interrupts). */
ASM_FUNC("asm/core", iFlushCache);

/* Changes the CPU configuration (version for use inside interrupts). */
ASM_FUNC("asm/core", iCpuConfig);

/* Stops a data transfer to the IO processor. */
ASM_FUNC("asm/core", sceSifStopDma);

/* Sets the function that runs when the CPU timer fires. */
ASM_FUNC("asm/core", SetCPUTimerHandler);

/* Sets the CPU timer. */
ASM_FUNC("asm/core", SetCPUTimer);

/* Saves extra console settings. */
ASM_FUNC("asm/core", SetOsdConfigParam2);

/* Reads extra console settings. */
ASM_FUNC("asm/core", GetOsdConfigParam2);

/* Reads the graphics chip interrupt mask. */
ASM_FUNC("asm/core", GsGetIMR);

/* Reads the graphics chip interrupt mask (version for use inside interrupts). */
ASM_FUNC("asm/core", iGsGetIMR);

/* Sets the graphics chip interrupt mask. */
ASM_FUNC("asm/core", GsPutIMR);

/* Sets the graphics chip interrupt mask (version for use inside interrupts). */
ASM_FUNC("asm/core", iGsPutIMR);

/* Sets the function that handles the graphics interface interrupt. */
ASM_FUNC("asm/core", SetPgifHandler);

/* Sets the flags that the screen refresh (vsync) updates. */
ASM_FUNC("asm/core", SetVSyncFlag);

ASM_FUNC("asm/core", rfu_122_syscall);

/* Prints a debug text message through the console. */
ASM_FUNC("asm/core", kernel_print);

/* Checks whether a data transfer to the IO processor is done. */
ASM_FUNC("asm/core", sceSifDmaStat);

/* Checks whether a data transfer is done (version for use inside interrupts). */
ASM_FUNC("asm/core", isceSifDmaStat);

/* Starts a data transfer to the IO processor. */
ASM_FUNC("asm/core", sceSifSetDma);

/* Starts a data transfer to the IO processor (version for use inside interrupts). */
ASM_FUNC("asm/core", isceSifSetDma);

/* Turns on chained data transfers to the IO processor. */
ASM_FUNC("asm/core", sceSifSetDChain);

/* Turns on chained data transfers (version for use inside interrupts). */
ASM_FUNC("asm/core", isceSifSetDChain);

/* Writes a communication register shared with the IO processor. */
ASM_FUNC("asm/core", sceSifSetReg);

/* Reads a communication register shared with the IO processor. */
ASM_FUNC("asm/core", sceSifGetReg);

/* Starts the console built-in menu program. */
ASM_FUNC("asm/core", ExecOSD);

/* Calls the debug link (DECI2) service. */
ASM_FUNC("asm/core", Deci2Call);

/* Tells which mode the console is in (PS2 or PS1). */
ASM_FUNC("asm/core", PSMode);

/* Tells which type of console this is. */
ASM_FUNC("asm/core", MachineType);

/* Gives how much memory the console has. */
ASM_FUNC("asm/core", GetMemorySize);

/* Resets the memory page table. */
ASM_FUNC("asm/core", InitTLB);

/* Clears a library flag back to zero. */
void libc_clear_flag(void)
{
    g_libc_flag = 0;
}

/* Waits for the start of the screen refresh interval. */
ASM_FUNC("asm/core", WaitVblankStartIntc);
