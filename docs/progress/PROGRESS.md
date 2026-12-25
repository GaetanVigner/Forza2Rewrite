# Forza Motorsport 2: rewrite progress

Generated on 2026-12-25 by [Any360](https://github.com/GaetanVigner/Any360)'s `tools/title_progress.py`. Built and tested with Any360 0.1.1391 (33aaad82). What is still missing, step by step: [ROADMAP.md](ROADMAP.md). Every function: [functions.csv](functions.csv). Counts: [progress.json](progress.json).

![Progress](progress.svg)

## Where it stands

| Axis | Done | Of | Share | Notes |
|---|---|---|---|---|
| System calls on `any360::sys` | 251 | 265 | 95% | all eight groups, by default (`--any360_sys_groups=none` for ReXGlue's kernel) |
| Graphics on `any360::gfx` (GPU features Any360 handles) | 285 | 286 | 100% | by default (`--any360_gpu=false` for ReXGlue's GPU) |
| Host (XEX loader, address space, threads, window, input, audio output) | 0 | 2 | 0% | ReXGlue's host runs the title; Any360 steps 13 and 14 |
| Game functions rewritten in C++ | 0 | 42,620 | 0% | 0 more verified against the original in the sandbox |
| Library functions (SDK, middleware) replaced | 170 | 3,384 | 5.0% | replaced as units, not decompiled |
| Middleware functions (third-party physics, AI, scripting, video) | - | 4,407 | - | kept recompiled or relinked from the vendor's library, not rewritten |
| Instructions of rewritten functions | 6,772 | 1,951,981 | 0.3% | PowerPC instructions of the original |

## System calls

The 265 kernel and XAM functions the title imports, by the group a title switches to `any360::sys` at once. **any360**: on any360::sys in this title. **ready**: native in Any360, not switched on in this title yet. **unbound**: native in Any360, bound by nothing yet: ReXGlue's runtime answers it. **runtime**: ReXGlue's runtime, not in Any360. **stub**: a stub in every runtime. **missing**: provided by nothing.

| Group | any360 | ready | unbound | runtime | stub | missing | Total |
|---|---|---|---|---|---|---|---|
| stateless | 38 | 0 | 0 | 0 | 0 | 0 | 38 |
| files | 17 | 0 | 0 | 0 | 0 | 0 | 17 |
| objects | 23 | 0 | 0 | 0 | 0 | 0 | 23 |
| threads | 35 | 0 | 0 | 0 | 0 | 0 | 35 |
| memory | 19 | 0 | 0 | 0 | 0 | 0 | 19 |
| xam | 85 | 0 | 0 | 0 | 3 | 0 | 88 |
| input | 3 | 0 | 0 | 0 | 0 | 0 | 3 |
| audio | 21 | 0 | 0 | 0 | 0 | 0 | 21 |
| video | 10 | 0 | 11 | 0 | 0 | 0 | 21 |

<details><summary>Every call</summary>

| Group | Library | Function | State |
|---|---|---|---|
| stateless | xboxkrnl | `DbgBreakPoint` | any360 |
| stateless | xboxkrnl | `DbgPrint` | any360 |
| stateless | xboxkrnl | `ExGetXConfigSetting` | any360 |
| stateless | xboxkrnl | `KeBugCheck` | any360 |
| stateless | xboxkrnl | `KeBugCheckEx` | any360 |
| stateless | xboxkrnl | `RtlCaptureContext` | any360 |
| stateless | xboxkrnl | `RtlCompareMemoryUlong` | any360 |
| stateless | xboxkrnl | `RtlFillMemoryUlong` | any360 |
| stateless | xboxkrnl | `RtlImageXexHeaderField` | any360 |
| stateless | xboxkrnl | `RtlInitAnsiString` | any360 |
| stateless | xboxkrnl | `RtlInitUnicodeString` | any360 |
| stateless | xboxkrnl | `RtlMultiByteToUnicodeN` | any360 |
| stateless | xboxkrnl | `RtlNtStatusToDosError` | any360 |
| stateless | xboxkrnl | `RtlRaiseException` | any360 |
| stateless | xboxkrnl | `RtlTimeFieldsToTime` | any360 |
| stateless | xboxkrnl | `RtlTimeToTimeFields` | any360 |
| stateless | xboxkrnl | `RtlUnicodeToMultiByteN` | any360 |
| stateless | xboxkrnl | `RtlUnwind` | any360 |
| stateless | xam | `XGetAVPack` | any360 |
| stateless | xam | `XGetGameRegion` | any360 |
| stateless | xam | `XGetLanguage` | any360 |
| stateless | xam | `XamGetExecutionId` | any360 |
| stateless | xam | `XamGetSystemVersion` | any360 |
| stateless | xam | `XamVoiceClose` | any360 |
| stateless | xam | `XamVoiceCreate` | any360 |
| stateless | xam | `XamVoiceHeadsetPresent` | any360 |
| stateless | xam | `XamVoiceSubmitPacket` | any360 |
| stateless | xboxkrnl | `XeCryptSha` | any360 |
| stateless | xboxkrnl | `XeCryptShaFinal` | any360 |
| stateless | xboxkrnl | `XeCryptShaInit` | any360 |
| stateless | xboxkrnl | `XeCryptShaUpdate` | any360 |
| stateless | xboxkrnl | `XeKeysConsolePrivateKeySign` | any360 |
| stateless | xboxkrnl | `XeKeysConsoleSignatureVerification` | any360 |
| stateless | xboxkrnl | `__C_specific_handler` | any360 |
| stateless | xboxkrnl | `_vsnprintf` | any360 |
| stateless | xboxkrnl | `sprintf` | any360 |
| stateless | xboxkrnl | `vsprintf` | any360 |
| stateless | xboxkrnl | `vswprintf` | any360 |
| files | xboxkrnl | `FscSetCacheElementCount` | any360 |
| files | xboxkrnl | `IoDismountVolumeByFileHandle` | any360 |
| files | xboxkrnl | `NtCreateFile` | any360 |
| files | xboxkrnl | `NtDeviceIoControlFile` | any360 |
| files | xboxkrnl | `NtFlushBuffersFile` | any360 |
| files | xboxkrnl | `NtOpenFile` | any360 |
| files | xboxkrnl | `NtQueryDirectoryFile` | any360 |
| files | xboxkrnl | `NtQueryFullAttributesFile` | any360 |
| files | xboxkrnl | `NtQueryInformationFile` | any360 |
| files | xboxkrnl | `NtQueryVolumeInformationFile` | any360 |
| files | xboxkrnl | `NtReadFile` | any360 |
| files | xboxkrnl | `NtSetInformationFile` | any360 |
| files | xboxkrnl | `NtWriteFile` | any360 |
| files | xboxkrnl | `ObCreateSymbolicLink` | any360 |
| files | xboxkrnl | `ObDeleteSymbolicLink` | any360 |
| files | xboxkrnl | `StfsControlDevice` | any360 |
| files | xboxkrnl | `StfsCreateDevice` | any360 |
| objects | xboxkrnl | `KeInitializeSemaphore` | any360 |
| objects | xboxkrnl | `KeReleaseSemaphore` | any360 |
| objects | xboxkrnl | `KeResetEvent` | any360 |
| objects | xboxkrnl | `KeSetEvent` | any360 |
| objects | xboxkrnl | `KeWaitForMultipleObjects` | any360 |
| objects | xboxkrnl | `KeWaitForSingleObject` | any360 |
| objects | xboxkrnl | `NtCancelTimer` | any360 |
| objects | xboxkrnl | `NtClearEvent` | any360 |
| objects | xboxkrnl | `NtClose` | any360 |
| objects | xboxkrnl | `NtCreateEvent` | any360 |
| objects | xboxkrnl | `NtCreateMutant` | any360 |
| objects | xboxkrnl | `NtCreateSemaphore` | any360 |
| objects | xboxkrnl | `NtCreateTimer` | any360 |
| objects | xboxkrnl | `NtDuplicateObject` | any360 |
| objects | xboxkrnl | `NtReleaseMutant` | any360 |
| objects | xboxkrnl | `NtReleaseSemaphore` | any360 |
| objects | xboxkrnl | `NtSetEvent` | any360 |
| objects | xboxkrnl | `NtSetTimerEx` | any360 |
| objects | xboxkrnl | `NtSignalAndWaitForSingleObjectEx` | any360 |
| objects | xboxkrnl | `NtWaitForMultipleObjectsEx` | any360 |
| objects | xboxkrnl | `NtWaitForSingleObjectEx` | any360 |
| objects | xboxkrnl | `ObDereferenceObject` | any360 |
| objects | xboxkrnl | `ObReferenceObjectByHandle` | any360 |
| threads | xboxkrnl | `ExCreateThread` | any360 |
| threads | xboxkrnl | `ExTerminateThread` | any360 |
| threads | xboxkrnl | `HalReturnToFirmware` | any360 |
| threads | xboxkrnl | `InterlockedFlushSList` | any360 |
| threads | xboxkrnl | `InterlockedPopEntrySList` | any360 |
| threads | xboxkrnl | `KeAcquireSpinLockAtRaisedIrql` | any360 |
| threads | xboxkrnl | `KeDelayExecutionThread` | any360 |
| threads | xboxkrnl | `KeEnterCriticalRegion` | any360 |
| threads | xboxkrnl | `KeGetCurrentProcessType` | any360 |
| threads | xboxkrnl | `KeLeaveCriticalRegion` | any360 |
| threads | xboxkrnl | `KeQueryBasePriorityThread` | any360 |
| threads | xboxkrnl | `KeQueryPerformanceFrequency` | any360 |
| threads | xboxkrnl | `KeQuerySystemTime` | any360 |
| threads | xboxkrnl | `KeRaiseIrqlToDpcLevel` | any360 |
| threads | xboxkrnl | `KeReleaseSpinLockFromRaisedIrql` | any360 |
| threads | xboxkrnl | `KeResumeThread` | any360 |
| threads | xboxkrnl | `KeSetAffinityThread` | any360 |
| threads | xboxkrnl | `KeSetBasePriorityThread` | any360 |
| threads | xboxkrnl | `KeSetCurrentStackPointers` | any360 |
| threads | xboxkrnl | `KeTlsAlloc` | any360 |
| threads | xboxkrnl | `KeTlsFree` | any360 |
| threads | xboxkrnl | `KeTlsGetValue` | any360 |
| threads | xboxkrnl | `KeTlsSetValue` | any360 |
| threads | xboxkrnl | `KfAcquireSpinLock` | any360 |
| threads | xboxkrnl | `KfLowerIrql` | any360 |
| threads | xboxkrnl | `KfReleaseSpinLock` | any360 |
| threads | xboxkrnl | `KiApcNormalRoutineNop` | any360 |
| threads | xboxkrnl | `NtResumeThread` | any360 |
| threads | xboxkrnl | `NtSuspendThread` | any360 |
| threads | xboxkrnl | `NtYieldExecution` | any360 |
| threads | xboxkrnl | `RtlEnterCriticalSection` | any360 |
| threads | xboxkrnl | `RtlInitializeCriticalSection` | any360 |
| threads | xboxkrnl | `RtlInitializeCriticalSectionAndSpinCount` | any360 |
| threads | xboxkrnl | `RtlLeaveCriticalSection` | any360 |
| threads | xboxkrnl | `RtlTryEnterCriticalSection` | any360 |
| memory | xboxkrnl | `ExAllocatePool` | any360 |
| memory | xboxkrnl | `ExFreePool` | any360 |
| memory | xboxkrnl | `KeLockL2` | any360 |
| memory | xboxkrnl | `KeUnlockL2` | any360 |
| memory | xboxkrnl | `MmAllocatePhysicalMemoryEx` | any360 |
| memory | xboxkrnl | `MmCreateKernelStack` | any360 |
| memory | xboxkrnl | `MmDeleteKernelStack` | any360 |
| memory | xboxkrnl | `MmFreePhysicalMemory` | any360 |
| memory | xboxkrnl | `MmGetPhysicalAddress` | any360 |
| memory | xboxkrnl | `MmQueryAddressProtect` | any360 |
| memory | xboxkrnl | `MmQueryAllocationSize` | any360 |
| memory | xboxkrnl | `MmSetAddressProtect` | any360 |
| memory | xboxkrnl | `NtAllocateVirtualMemory` | any360 |
| memory | xboxkrnl | `NtFreeVirtualMemory` | any360 |
| memory | xboxkrnl | `NtQueryVirtualMemory` | any360 |
| memory | xboxkrnl | `RtlFreeAnsiString` | any360 |
| memory | xboxkrnl | `RtlUnicodeStringToAnsiString` | any360 |
| memory | xam | `XamAlloc` | any360 |
| memory | xam | `XamFree` | any360 |
| xam | xboxkrnl | `ExRegisterTitleTerminateNotification` | any360 |
| xam | xam | `NetDll_WSACleanup` | any360 |
| xam | xam | `NetDll_WSAGetLastError` | any360 |
| xam | xam | `NetDll_WSAGetOverlappedResult` | any360 |
| xam | xam | `NetDll_WSARecv` | any360 |
| xam | xam | `NetDll_WSARecvFrom` | any360 |
| xam | xam | `NetDll_WSASend` | any360 |
| xam | xam | `NetDll_WSASendTo` | any360 |
| xam | xam | `NetDll_WSAStartup` | any360 |
| xam | xam | `NetDll_XNetCleanup` | any360 |
| xam | xam | `NetDll_XNetConnect` | any360 |
| xam | xam | `NetDll_XNetCreateKey` | any360 |
| xam | xam | `NetDll_XNetGetConnectStatus` | stub |
| xam | xam | `NetDll_XNetGetEthernetLinkStatus` | any360 |
| xam | xam | `NetDll_XNetGetTitleXnAddr` | any360 |
| xam | xam | `NetDll_XNetInAddrToString` | any360 |
| xam | xam | `NetDll_XNetInAddrToXnAddr` | any360 |
| xam | xam | `NetDll_XNetQosListen` | any360 |
| xam | xam | `NetDll_XNetQosLookup` | any360 |
| xam | xam | `NetDll_XNetQosRelease` | any360 |
| xam | xam | `NetDll_XNetRandom` | any360 |
| xam | xam | `NetDll_XNetRegisterKey` | stub |
| xam | xam | `NetDll_XNetServerToInAddr` | any360 |
| xam | xam | `NetDll_XNetStartup` | any360 |
| xam | xam | `NetDll_XNetUnregisterInAddr` | any360 |
| xam | xam | `NetDll_XNetUnregisterKey` | stub |
| xam | xam | `NetDll_XNetXnAddrToInAddr` | any360 |
| xam | xam | `NetDll___WSAFDIsSet` | any360 |
| xam | xam | `NetDll_bind` | any360 |
| xam | xam | `NetDll_closesocket` | any360 |
| xam | xam | `NetDll_connect` | any360 |
| xam | xam | `NetDll_getsockname` | any360 |
| xam | xam | `NetDll_getsockopt` | any360 |
| xam | xam | `NetDll_inet_addr` | any360 |
| xam | xam | `NetDll_ioctlsocket` | any360 |
| xam | xam | `NetDll_recv` | any360 |
| xam | xam | `NetDll_select` | any360 |
| xam | xam | `NetDll_send` | any360 |
| xam | xam | `NetDll_setsockopt` | any360 |
| xam | xam | `NetDll_shutdown` | any360 |
| xam | xam | `NetDll_socket` | any360 |
| xam | xam | `XMsgCancelIORequest` | any360 |
| xam | xam | `XMsgInProcessCall` | any360 |
| xam | xam | `XMsgStartIORequest` | any360 |
| xam | xam | `XMsgStartIORequestEx` | any360 |
| xam | xam | `XNetLogonGetTitleID` | any360 |
| xam | xam | `XNotifyGetNext` | any360 |
| xam | xam | `XamContentClose` | any360 |
| xam | xam | `XamContentCreateEnumerator` | any360 |
| xam | xam | `XamContentCreateEx` | any360 |
| xam | xam | `XamContentDelete` | any360 |
| xam | xam | `XamContentFlush` | any360 |
| xam | xam | `XamContentGetCreator` | any360 |
| xam | xam | `XamContentGetDeviceData` | any360 |
| xam | xam | `XamContentGetDeviceState` | any360 |
| xam | xam | `XamCreateEnumeratorHandle` | any360 |
| xam | xam | `XamEnumerate` | any360 |
| xam | xam | `XamGetPrivateEnumStructureFromHandle` | any360 |
| xam | xam | `XamLoaderGetLaunchData` | any360 |
| xam | xam | `XamLoaderGetLaunchDataSize` | any360 |
| xam | xam | `XamLoaderLaunchTitle` | any360 |
| xam | xam | `XamLoaderSetLaunchData` | any360 |
| xam | xam | `XamLoaderTerminateTitle` | any360 |
| xam | xam | `XamNotifyCreateListener` | any360 |
| xam | xam | `XamSessionCreateHandle` | any360 |
| xam | xam | `XamSessionRefObjByHandle` | any360 |
| xam | xam | `XamShowDeviceSelectorUI` | any360 |
| xam | xam | `XamShowDirtyDiscErrorUI` | any360 |
| xam | xam | `XamShowFriendsUI` | any360 |
| xam | xam | `XamShowGamerCardUIForXUID` | any360 |
| xam | xam | `XamShowKeyboardUI` | any360 |
| xam | xam | `XamShowMessageBoxUI` | any360 |
| xam | xam | `XamShowMessageBoxUIEx` | any360 |
| xam | xam | `XamShowSigninUI` | any360 |
| xam | xam | `XamTaskCloseHandle` | any360 |
| xam | xam | `XamTaskSchedule` | any360 |
| xam | xam | `XamTaskShouldExit` | any360 |
| xam | xam | `XamUserAreUsersFriends` | any360 |
| xam | xam | `XamUserCheckPrivilege` | any360 |
| xam | xam | `XamUserCreateStatsEnumerator` | any360 |
| xam | xam | `XamUserGetName` | any360 |
| xam | xam | `XamUserGetSigninState` | any360 |
| xam | xam | `XamUserGetXUID` | any360 |
| xam | xam | `XamUserReadProfileSettings` | any360 |
| xam | xboxkrnl | `XexCheckExecutablePrivilege` | any360 |
| xam | xboxkrnl | `XexGetModuleHandle` | any360 |
| xam | xboxkrnl | `XexGetModuleSection` | any360 |
| xam | xboxkrnl | `XexGetProcedureAddress` | any360 |
| input | xam | `XamInputGetCapabilities` | any360 |
| input | xam | `XamInputGetState` | any360 |
| input | xam | `XamInputSetState` | any360 |
| audio | xboxkrnl | `XAudioGetVoiceCategoryVolume` | any360 |
| audio | xboxkrnl | `XAudioGetVoiceCategoryVolumeChangeMask` | any360 |
| audio | xboxkrnl | `XAudioRegisterRenderDriverClient` | any360 |
| audio | xboxkrnl | `XAudioSubmitRenderDriverFrame` | any360 |
| audio | xboxkrnl | `XAudioUnregisterRenderDriverClient` | any360 |
| audio | xboxkrnl | `XMACreateContext` | any360 |
| audio | xboxkrnl | `XMADisableContext` | any360 |
| audio | xboxkrnl | `XMAEnableContext` | any360 |
| audio | xboxkrnl | `XMAGetInputBufferReadOffset` | any360 |
| audio | xboxkrnl | `XMAGetOutputBufferReadOffset` | any360 |
| audio | xboxkrnl | `XMAGetOutputBufferWriteOffset` | any360 |
| audio | xboxkrnl | `XMAInitializeContext` | any360 |
| audio | xboxkrnl | `XMAIsInputBuffer0Valid` | any360 |
| audio | xboxkrnl | `XMAIsInputBuffer1Valid` | any360 |
| audio | xboxkrnl | `XMAIsOutputBufferValid` | any360 |
| audio | xboxkrnl | `XMAReleaseContext` | any360 |
| audio | xboxkrnl | `XMASetInputBuffer0Valid` | any360 |
| audio | xboxkrnl | `XMASetInputBuffer1Valid` | any360 |
| audio | xboxkrnl | `XMASetInputBufferReadOffset` | any360 |
| audio | xboxkrnl | `XMASetOutputBufferReadOffset` | any360 |
| audio | xboxkrnl | `XMASetOutputBufferValid` | any360 |
| video | xboxkrnl | `VdCallGraphicsNotificationRoutines` | any360 |
| video | xboxkrnl | `VdEnableDisableClockGating` | unbound |
| video | xboxkrnl | `VdEnableRingBufferRPtrWriteBack` | any360 |
| video | xboxkrnl | `VdGetCurrentDisplayGamma` | unbound |
| video | xboxkrnl | `VdGetCurrentDisplayInformation` | unbound |
| video | xboxkrnl | `VdGetSystemCommandBuffer` | any360 |
| video | xboxkrnl | `VdInitializeEngines` | any360 |
| video | xboxkrnl | `VdInitializeRingBuffer` | any360 |
| video | xboxkrnl | `VdInitializeScalerCommandBuffer` | any360 |
| video | xboxkrnl | `VdIsHSIOTrainingSucceeded` | unbound |
| video | xboxkrnl | `VdPersistDisplay` | unbound |
| video | xboxkrnl | `VdQueryVideoFlags` | unbound |
| video | xboxkrnl | `VdQueryVideoMode` | unbound |
| video | xboxkrnl | `VdRetrainEDRAM` | unbound |
| video | xboxkrnl | `VdRetrainEDRAMWorker` | unbound |
| video | xboxkrnl | `VdSetDisplayMode` | unbound |
| video | xboxkrnl | `VdSetGraphicsInterruptCallback` | any360 |
| video | xboxkrnl | `VdSetSystemCommandBufferGpuIdentifierAddress` | any360 |
| video | xboxkrnl | `VdShutdownEngines` | any360 |
| video | xboxkrnl | `VdSwap` | any360 |
| video | xam | `XGetVideoMode` | unbound |

</details>

## Graphics

What `any360::gfx` handles of the Xbox 360 GPU (the same for every title; a title uses a part of it). In this title: by default (`--any360_gpu=false` for ReXGlue's GPU).

| Family | Native | Not yet | Total |
|---|---|---|---|
| command processor | 43 | 0 | 43 |
| primitive types | 11 | 0 | 11 |
| render features | 55 | 0 | 55 |
| render target formats | 14 | 0 | 14 |
| shader ALU scalar | 50 | 0 | 50 |
| shader ALU vector | 30 | 0 | 30 |
| shader control flow | 16 | 0 | 16 |
| shader fetch | 9 | 0 | 9 |
| texture formats | 42 | 1 | 43 |
| vertex formats | 15 | 0 | 15 |

## Game code

Every function of the executable by module (named address ranges; the rest by 1 MB area until symbol recovery names them). **native**: rewritten: bound to C++. **verified**: checked against the original in the sandbox. **library**: SDK code, replaced as a unit by Any360. **middleware**: third-party engine code (physics, AI, video ...): kept or relinked, not rewritten. **recompiled**: recompiled PowerPC, still to rewrite.

| Module | Kind | Functions | Instructions | Native | Verified | Still recompiled | Native share |
|---|---|---|---|---|---|---|---|
| code 822xxxxx | game | 5,695 | 258,769 | 0 | 0 | 5,695 | 0% |
| code 825xxxxx | game | 4,597 | 253,776 | 0 | 0 | 4,597 | 0% |
| code 828xxxxx | game | 15,787 | 242,383 | 0 | 0 | 15,787 | 0% |
| code 824xxxxx | game | 3,870 | 185,477 | 0 | 0 | 3,870 | 0% |
| code 826xxxxx | game | 2,931 | 172,976 | 0 | 0 | 2,931 | 0% |
| code 827xxxxx | game | 2,223 | 144,084 | 0 | 0 | 2,223 | 0% |
| XDK D3DX and XGraphics (shader compiler) | library | 1,116 | 108,845 | 2 | 0 | 1,114 | 0.2% |
| code 823xxxxx | game | 2,193 | 106,478 | 0 | 0 | 2,193 | 0% |
| FMOD Ex and FMOD event system (version not established) | middleware | 1,263 | 84,851 | 0 | 0 | 1,263 | 0% |
| MGS XTS title-server client (Xts.WebServices, ShipSpring07) | middleware | 2,536 | 83,709 | 0 | 0 | 2,536 | 0% |
| code 829xxxxx | game | 4,538 | 76,121 | 0 | 0 | 4,538 | 0% |
| code 821xxxxx | game | 786 | 48,729 | 0 | 0 | 786 | 0% |
| XDK audio (XAudio, XMA) | library | 505 | 41,685 | 8 | 0 | 497 | 1.6% |
| C runtime (CRT) | library | 564 | 33,784 | 20 | 0 | 544 | 3.5% |
| XDK D3D runtime | library | 571 | 31,111 | 136 | 0 | 435 | 24% |
| Lua 5.1.1 | middleware | 475 | 23,417 | 0 | 0 | 475 | 0% |
| XDK Xbox Live and voice (XOnline, XHV) | library | 373 | 20,604 | 0 | 0 | 373 | 0% |
| Bink video | middleware | 133 | 16,748 | 0 | 0 | 133 | 0% |
| XAPI (Win32 layer over the kernel and XAM) | library | 225 | 13,092 | 4 | 0 | 221 | 1.8% |
| zlib 1.2.3 | library | 30 | 5,342 | 0 | 0 | 30 | 0% |

<details><summary>The 170 rewritten functions</summary>

| Address | Module | Instructions | Handler | File |
|---|---|---|---|---|
| `823697D8` | XDK D3D runtime | 35 | `D3dState` | xdk_natives.cpp |
| `82369FF0` | XDK D3D runtime | 4 | `D3dState` | xdk_natives.cpp |
| `8236A1F8` | XDK D3D runtime | 38 | `D3dState` | xdk_natives.cpp |
| `8236A340` | XDK D3D runtime | 38 | `D3dState` | xdk_natives.cpp |
| `8236A460` | XDK D3D runtime | 71 | `D3dState` | xdk_natives.cpp |
| `8236C208` | XDK D3D runtime | 94 | `D3dState` | xdk_natives.cpp |
| `8236D958` | XDK D3D runtime | 63 | `D3dSetShaderConstants` | xdk_natives.cpp |
| `8236DA60` | XDK D3D runtime | 63 | `D3dState` | xdk_natives.cpp |
| `8236DB68` | XDK D3D runtime | 23 | `D3dState` | xdk_natives.cpp |
| `8236DBC8` | XDK D3D runtime | 23 | `D3dState` | xdk_natives.cpp |
| `8236DC28` | XDK D3D runtime | 21 | `D3dState` | xdk_natives.cpp |
| `8236DC80` | XDK D3D runtime | 21 | `D3dState` | xdk_natives.cpp |
| `8236DD10` | XDK D3D runtime | 111 | `D3dState` | xdk_natives.cpp |
| `8236E010` | XDK D3D runtime | 115 | `D3dState` | xdk_natives.cpp |
| `8236E228` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `8236EA60` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `8236EA80` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236EA90` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `8236EAB0` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236EAC0` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `8236EAE8` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236EAF8` | XDK D3D runtime | 32 | `D3dState` | xdk_natives.cpp |
| `8236EB78` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236EB88` | XDK D3D runtime | 31 | `D3dState` | xdk_natives.cpp |
| `8236EC08` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236EC18` | XDK D3D runtime | 31 | `D3dState` | xdk_natives.cpp |
| `8236EC98` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236ECA8` | XDK D3D runtime | 31 | `D3dState` | xdk_natives.cpp |
| `8236ED28` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236ED38` | XDK D3D runtime | 23 | `D3dState` | xdk_natives.cpp |
| `8236ED98` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236EDA8` | XDK D3D runtime | 23 | `D3dState` | xdk_natives.cpp |
| `8236EE18` | XDK D3D runtime | 23 | `D3dState` | xdk_natives.cpp |
| `8236EE88` | XDK D3D runtime | 33 | `D3dState` | xdk_natives.cpp |
| `8236EF88` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `8236EFA8` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236EFB8` | XDK D3D runtime | 39 | `D3dState` | xdk_natives.cpp |
| `8236F058` | XDK D3D runtime | 32 | `D3dState` | xdk_natives.cpp |
| `8236F180` | XDK D3D runtime | 14 | `D3dState` | xdk_natives.cpp |
| `8236F1C0` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `8236F1E0` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236F1F0` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `8236F218` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236F268` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `8236F290` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236F2A0` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `8236F2C0` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236F2D0` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `8236F2F8` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236F308` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `8236F330` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236F340` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `8236F360` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236F370` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `8236F390` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236F3A0` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `8236F3C8` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236F3D8` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `8236F400` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236F410` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `8236F430` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236F440` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `8236F460` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `8236F480` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `8236F4A0` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `8236F4C0` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `8236F4E0` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `8236F500` | XDK D3D runtime | 16 | `D3dState` | xdk_natives.cpp |
| `8236F558` | XDK D3D runtime | 41 | `D3dState` | xdk_natives.cpp |
| `8236F620` | XDK D3D runtime | 38 | `D3dState` | xdk_natives.cpp |
| `8236F6C8` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `8236F6E8` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236F938` | XDK D3D runtime | 8 | `D3dState` | xdk_natives.cpp |
| `8236F958` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `8236F980` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `8236F9A8` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `8236F9D0` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `8236F9F8` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `8236FA20` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `8236FA48` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `8236FA68` | XDK D3D runtime | 8 | `D3dState` | xdk_natives.cpp |
| `8236FA88` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `8236FAB0` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `8236FAD8` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `8236FB00` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `8236FB28` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `8236FB50` | XDK D3D runtime | 9 | `D3dState` | xdk_natives.cpp |
| `8236FB78` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `8236FBA8` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236FBB8` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236FBC8` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236FBE8` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236FC08` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `8236FC38` | XDK D3D runtime | 16 | `D3dState` | xdk_natives.cpp |
| `82370028` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82370048` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `82370058` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82370080` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `823700A0` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `823700B0` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82370238` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82370258` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `82370268` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82370288` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `82370298` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `823702B8` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `823702C8` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `82370318` | XDK D3D runtime | 48 | `D3dState` | xdk_natives.cpp |
| `82370408` | XDK D3D runtime | 34 | `D3dState` | xdk_natives.cpp |
| `823704A0` | XDK D3D runtime | 48 | `D3dState` | xdk_natives.cpp |
| `82370590` | XDK D3D runtime | 33 | `D3dState` | xdk_natives.cpp |
| `82370628` | XDK D3D runtime | 15 | `D3dState` | xdk_natives.cpp |
| `82370668` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `82370718` | XDK D3D runtime | 26 | `D3dState` | xdk_natives.cpp |
| `82370780` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `82370948` | XDK D3D runtime | 3 | `D3dState` | xdk_natives.cpp |
| `823709D8` | XDK D3D runtime | 19 | `D3dState` | xdk_natives.cpp |
| `82370A28` | XDK D3D runtime | 7 | `D3dState` | xdk_natives.cpp |
| `82370A48` | XDK D3D runtime | 14 | `D3dState` | xdk_natives.cpp |
| `82370A80` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `82370A98` | XDK D3D runtime | 14 | `D3dState` | xdk_natives.cpp |
| `82370AD0` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `82370AE8` | XDK D3D runtime | 14 | `D3dState` | xdk_natives.cpp |
| `82370B20` | XDK D3D runtime | 5 | `D3dState` | xdk_natives.cpp |
| `82370B38` | XDK D3D runtime | 15 | `D3dState` | xdk_natives.cpp |
| `82370B90` | XDK D3D runtime | 15 | `D3dState` | xdk_natives.cpp |
| `82370BE8` | XDK D3D runtime | 15 | `D3dState` | xdk_natives.cpp |
| `82370C40` | XDK D3D runtime | 15 | `D3dState` | xdk_natives.cpp |
| `82370CF8` | XDK D3D runtime | 63 | `D3dState` | xdk_natives.cpp |
| `82370E48` | XDK D3D runtime | 71 | `D3dState` | xdk_natives.cpp |
| `82370F68` | XDK D3D runtime | 36 | `D3dState` | xdk_natives.cpp |
| `82371348` | XDK D3D runtime | 153 | `D3dState` | xdk_natives.cpp |
| `823715C0` | XDK D3D runtime | 31 | `D3dState` | xdk_natives.cpp |
| `82376FE8` | XDK D3D runtime | 37 | `D3dState` | xdk_natives.cpp |
| `82382928` | XDK D3D runtime | 48 | `D3dDirtyWords` | xdk_natives.cpp |
| `82382CC8` | XDK D3D runtime | 91 | `D3dDirtyConstants` | xdk_natives.cpp |
| `823B1050` | XDK D3DX and XGraphics (shader compiler) | 137 | `PngReadFilterRow` | xdk_natives.cpp |
| `823C58B8` | XDK D3DX and XGraphics (shader compiler) | 245 | `ZlibInflateFast` | xdk_natives.cpp |
| `823EFE68` | XDK audio (XAudio, XMA) | 1452 | `ANY360_XDK_BIND_XAUDIO_I3DL2` | xdk_natives.cpp |
| `823F2880` | XDK audio (XAudio, XMA) | 63 | `ANY360_XDK_BIND_XAUDIO_MIX_RAMP` | xdk_natives.cpp |
| `823F29A8` | XDK audio (XAudio, XMA) | 432 | `ANY360_XDK_BIND_XAUDIO_MIX` | xdk_natives.cpp |
| `823F3CD0` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `823F3DA0` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `823F3E08` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `823F3E70` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `823F3ED8` | XDK audio (XAudio, XMA) | 25 | `XAudioFill` | xdk_natives.cpp |
| `8240BAA8` | XAPI (Win32 layer over the kernel and XAM) | 271 | `XMemCpy` | xdk_natives.cpp |
| `8240BDF0` | XAPI (Win32 layer over the kernel and XAM) | 260 | `XMemSet` | xdk_natives.cpp |
| `824117D0` | XAPI (Win32 layer over the kernel and XAM) | 6 | `XapiSetLastError` | xdk_natives.cpp |
| `82411820` | XAPI (Win32 layer over the kernel and XAM) | 8 | `XapiGetLastError` | xdk_natives.cpp |
| `82413D68` | C runtime (CRT) | 199 | `CrtAtan2` | xdk_natives.cpp |
| `82413E98` | C runtime (CRT) | 119 | `CrtCeilNative` | xdk_natives.cpp |
| `82413ED8` | C runtime (CRT) | 146 | `CrtSin` | xdk_natives.cpp |
| `82413FA8` | C runtime (CRT) | 160 | `CrtCos` | xdk_natives.cpp |
| `82414080` | C runtime (CRT) | 179 | `CrtFloorNative` | xdk_natives.cpp |
| `82414530` | C runtime (CRT) | 144 | `CrtMemset` | xdk_natives.cpp |
| `824145D0` | C runtime (CRT) | 112 | `CrtStricmp` | xdk_natives.cpp |
| `82415C58` | C runtime (CRT) | 23 | `CrtStrncpy` | xdk_natives.cpp |
| `82416948` | C runtime (CRT) | 9 | `CrtWcslen` | xdk_natives.cpp |
| `82416970` | C runtime (CRT) | 22 | `CrtStrrchr` | xdk_natives.cpp |
| `82417180` | C runtime (CRT) | 15 | `CrtStrchr` | xdk_natives.cpp |
| `824171C0` | C runtime (CRT) | 17 | `CrtWcscmp` | xdk_natives.cpp |
| `82417300` | C runtime (CRT) | 50 | `CrtAsin` | xdk_natives.cpp |
| `8241CFB8` | C runtime (CRT) | 10 | `CrtSetExp` | xdk_natives.cpp |
| `8241CFE0` | C runtime (CRT) | 6 | `CrtGetExp` | xdk_natives.cpp |
| `8241D030` | C runtime (CRT) | 33 | `CrtSptype` | xdk_natives.cpp |
| `8241DE18` | C runtime (CRT) | 5 | `CrtTolower` | xdk_natives.cpp |
| `82757FC0` | C runtime (CRT) | 5 | `CrtToupper` | xdk_natives.cpp |
| `82758708` | C runtime (CRT) | 19 | `CrtStrncat` | xdk_natives.cpp |
| `82803CE8` | C runtime (CRT) | 23 | `CrtWcsncpy` | xdk_natives.cpp |

</details>

## Host

Any360's own steps towards hosting a title without ReXGlue's runtime ([Any360 README](https://github.com/GaetanVigner/Any360#state)).

| Step | What | State |
|---|---|---|
| 9 | no call reaching the runtime: every path, the raw hard drive devices, the profile defaults on `any360::sys` | done (Crackdown; the host stays ReXGlue's until step 13) |
| 10 | a second title (The Simpsons Game) on the full system binding | done (all groups, levels, saves, sound, gamepad) |
| 11 | third and fourth titles (Test Drive Unlimited, Sonic 06) | partial: Test Drive Unlimited boots to its title screen with all eight groups on `any360::sys` and no call reaching the runtime; gameplay, saves and sound not checked yet; Sonic 06 not started |
| 12 | paths no title took yet: `XMA*` decoding, STFS packages, several users, guide UIs, Live offline, xbdm | partial: 850 of 2,914 exports native with scenario tests; the reference stubs sorted ([docs/SYS_STUBS.md](https://github.com/GaetanVigner/Any360/blob/main/docs/SYS_STUBS.md)): none left to implement, all 114 Xenia stubs too answered natively (avatars, media, profile and user, content, information, Kinect, settings and others, guide screens, modules, input, network and notifications, the SMC and the last ones) (2 object and module calls, 10 content, network, callback and thread look-up calls, 9 language, memory, Xapi, IPTV and LZX decompression calls, 24 cryptography and key calls, 14 Win32 forms, 19 XAM information calls, 11 kernel calls, 16 guide and Kinect calls and 17 profile calls done), 255 debug only, 1,799 never seen |
| 13 | Any360's own host: XEX loader, address space, threads, guest dispatch, MMIO, devices | not started |
| 14 | the platform layer: window, input, audio, presenter on Windows and Linux (Steam Deck) | partial: SDL3 audio output only |
| 15 | graphics through `any360::gfx` only, no `rexgpu-xenos` | partial: three titles draw through `any360::gfx`, the GPU session's plan in [docs/GFX.md](https://github.com/GaetanVigner/Any360/blob/main/docs/GFX.md) |
| 16 | porting a new title: a converter served from GitHub (as AnyPS5) and built into the cross-platform launcher, from a XEX to a running build with no title-specific code in Any360 | not started |
