#pragma once
#include <ntddk.h>

//0x18 bytes (sizeof)
struct _PS_PROPERTY_SET
{
    struct _LIST_ENTRY ListHead;                                            //0x0
    ULONGLONG Lock;                                                         //0x10
};

//0x4 bytes (sizeof)
union _KSTACK_COUNT
{
    LONG Value;                                                             //0x0
    ULONG State : 3;                                                          //0x0
    ULONG StackCount : 29;                                                    //0x0
};

//0x1 bytes (sizeof)
union _KEXECUTE_OPTIONS
{
    UCHAR ExecuteDisable : 1;                                                 //0x0
    UCHAR ExecuteEnable : 1;                                                  //0x0
    UCHAR DisableThunkEmulation : 1;                                          //0x0
    UCHAR Permanent : 1;                                                      //0x0
    UCHAR ExecuteDispatchEnable : 1;                                          //0x0
    UCHAR ImageDispatchEnable : 1;                                            //0x0
    UCHAR DisableExceptionChainValidation : 1;                                //0x0
    UCHAR Spare : 1;                                                          //0x0
    volatile UCHAR ExecuteOptions;                                          //0x0
    UCHAR ExecuteOptionsNV;                                                 //0x0
};

//0x10 bytes (sizeof)
struct _KGROUP_MASK
{
    ULONGLONG Masks[2];                                                     //0x0
};

//0x10 bytes (sizeof)
struct _KAB_UM_PROCESS_CONTEXT
{
    struct _KAB_UM_PROCESS_TREE* Trees;                                     //0x0
    ULONG TreeCount;                                                        //0x8
};

//0x1c8 bytes (sizeof)
struct _KPROCESS
{
    struct _DISPATCHER_HEADER Header;                                       //0x0
    struct _LIST_ENTRY ProfileListHead;                                     //0x18
    ULONGLONG DirectoryTableBase;                                           //0x28
    struct _LIST_ENTRY ThreadListHead;                                      //0x30
    ULONG ProcessLock;                                                      //0x40
    ULONG ProcessTimerDelay;                                                //0x44
    ULONGLONG DeepFreezeStartTime;                                          //0x48
    struct _KAFFINITY_EX* Affinity;                                         //0x50
    struct _KAB_UM_PROCESS_CONTEXT AutoBoostState;                          //0x58
    struct _LIST_ENTRY ReadyListHead;                                       //0x68
    struct _SINGLE_LIST_ENTRY SwapListEntry;                                //0x78
    struct _KAFFINITY_EX* ActiveProcessors;                                 //0x80
    union
    {
        struct
        {
            ULONG AutoAlignment : 1;                                          //0x88
            ULONG DisableBoost : 1;                                           //0x88
            ULONG DisableQuantum : 1;                                         //0x88
            ULONG DeepFreeze : 1;                                             //0x88
            ULONG TimerVirtualization : 1;                                    //0x88
            ULONG CheckStackExtents : 1;                                      //0x88
            ULONG CacheIsolationEnabled : 1;                                  //0x88
            ULONG PpmPolicy : 4;                                              //0x88
            ULONG VaSpaceDeleted : 1;                                         //0x88
            ULONG MultiGroup : 1;                                             //0x88
            ULONG ForegroundProcess : 1;                                      //0x88
            ULONG ReservedFlags : 18;                                         //0x88
        };
        volatile LONG ProcessFlags;                                         //0x88
    };
    ULONG Spare0c;                                                          //0x8c
    CHAR BasePriority;                                                      //0x90
    CHAR QuantumReset;                                                      //0x91
    CHAR Visited;                                                           //0x92
    union _KEXECUTE_OPTIONS Flags;                                          //0x93
    struct _KGROUP_MASK ActiveGroupsMask;                                   //0x98
    ULONGLONG ActiveGroupPadding[2];                                        //0xa8
    struct _KI_IDEAL_PROCESSOR_ASSIGNMENT_BLOCK* IdealProcessorAssignmentBlock; //0xb8
    ULONGLONG Padding[6];                                                   //0xc0
    ULONG Padding2;                                                         //0xf0
    ULONG SchedulerAssistYieldBoostCount;                                   //0xf4
    LONGLONG SchedulerAssistYieldBoostAllowedTime;                          //0xf8
    ULONG Spare0d;                                                          //0x100
    USHORT IdealGlobalNode;                                                 //0x104
    USHORT Spare1;                                                          //0x106
    volatile union _KSTACK_COUNT StackCount;                                 //0x108
    struct _LIST_ENTRY ProcessListEntry;                                    //0x110
    ULONGLONG CycleTime;                                                    //0x120
    ULONGLONG ContextSwitches;                                              //0x128
    struct _KSCHEDULING_GROUP* SchedulingGroup;                             //0x130
    ULONGLONG KernelTime;                                                   //0x138
    ULONGLONG UserTime;                                                     //0x140
    ULONGLONG ReadyTime;                                                    //0x148
    ULONG FreezeCount;                                                      //0x150
    ULONG Spare4;                                                           //0x154
    ULONGLONG UserDirectoryTableBase;                                       //0x158
    UCHAR AddressPolicy;                                                    //0x160
    UCHAR Spare2[7];                                                        //0x161
    VOID* InstrumentationCallback;                                          //0x168
    union
    {
        ULONGLONG SecureHandle;                                             //0x170
        struct
        {
            ULONGLONG SecureProcess : 1;                                      //0x170
            ULONGLONG TrustedApp : 1;                                         //0x170
        } Flags;                                                            //0x170
    } SecureState;                                                          //0x170
    ULONGLONG KernelWaitTime;                                               //0x178
    ULONGLONG UserWaitTime;                                                 //0x180
    ULONGLONG LastRebalanceQpc;                                             //0x188
    VOID* PerProcessorCycleTimes;                                           //0x190
    ULONGLONG ExtendedFeatureDisableMask;                                   //0x198
    USHORT PrimaryGroup;                                                    //0x1a0
    USHORT Spare3[3];                                                       //0x1a2
    VOID* UserCetLogging;                                                   //0x1a8
    struct _LIST_ENTRY CpuPartitionList;                                    //0x1b0
    struct _KPROCESS_AVAILABLE_CPU_STATE* AvailableCpuState;                //0x1c0
};

//0x8 bytes (sizeof)
struct _EX_PUSH_LOCK
{
    union
    {
        struct
        {
            ULONGLONG Locked : 1;                                             //0x0
            ULONGLONG Waiting : 1;                                            //0x0
            ULONGLONG Waking : 1;                                             //0x0
            ULONGLONG MultipleShared : 1;                                     //0x0
            ULONGLONG Shared : 60;                                            //0x0
        };
        ULONGLONG Value;                                                    //0x0
        VOID* Ptr;                                                          //0x0
    };
};

//0x8 bytes (sizeof)
struct _EX_FAST_REF
{
    union
    {
        VOID* Object;                                                       //0x0
        ULONGLONG RefCnt : 4;                                                 //0x0
        ULONGLONG Value;                                                    //0x0
    };
};

//0x8 bytes (sizeof)
struct _RTL_AVL_TREE
{
    struct _RTL_BALANCED_NODE* Root;                                        //0x0
};

//0x8 bytes (sizeof)
struct _SE_AUDIT_PROCESS_CREATION_INFO
{
    struct _OBJECT_NAME_INFORMATION* ImageFileName;                         //0x0
};

//0x4 bytes (sizeof)
struct _MMSUPPORT_FLAGS
{
    union
    {
        struct
        {
            UCHAR WorkingSetType : 4;                                         //0x0
            UCHAR Reserved0 : 2;                                              //0x0
            UCHAR MaximumWorkingSetHard : 1;                                  //0x0
            UCHAR MinimumWorkingSetHard : 1;                                  //0x0
            UCHAR Reserved1 : 1;                                              //0x1
            UCHAR TrimmerState : 2;                                           //0x1
            UCHAR LinearAddressProtected : 1;                                 //0x1
            UCHAR PageStealers : 4;                                           //0x1
        };
        struct
        {
            USHORT u1;                                                      //0x0
            UCHAR MemoryPriority;                                           //0x2
            union
            {
                struct
                {
                    UCHAR WsleDeleted : 1;                                    //0x3
                    UCHAR SvmEnabled : 1;                                     //0x3
                    UCHAR ForceAge : 1;                                       //0x3
                    UCHAR ForceTrim : 1;                                      //0x3
                    UCHAR CommitReleaseState : 2;                             //0x3
                    UCHAR Reserved2 : 2;                                      //0x3
                };
                UCHAR u2;                                                   //0x3
            };
        };
        ULONG EntireFlags;                                                  //0x0
    };
};

//0xc0 bytes (sizeof)
struct _MMSUPPORT_INSTANCE
{
    ULONG NextPageColor;                                                    //0x0
    volatile ULONG PageFaultCount;                                          //0x4
    ULONGLONG TrimmedPageCount;                                             //0x8
    struct _MMWSL_INSTANCE* VmWorkingSetList;                               //0x10
    struct _LIST_ENTRY WorkingSetExpansionLinks;                            //0x18
    volatile ULONGLONG AgeDistribution[8];                                  //0x28
    struct _KGATE* ExitOutswapGate;                                         //0x68
    ULONGLONG MinimumWorkingSetSize;                                        //0x70
    ULONGLONG MaximumWorkingSetSize;                                        //0x78
    volatile ULONGLONG WorkingSetLeafSize;                                  //0x80
    volatile ULONGLONG WorkingSetLeafPrivateSize;                           //0x88
    volatile ULONGLONG WorkingSetSize;                                      //0x90
    volatile ULONGLONG WorkingSetPrivateSize;                               //0x98
    volatile ULONGLONG PeakWorkingSetSize;                                  //0xa0
    ULONG HardFaultCount;                                                   //0xa8
    USHORT LastTrimStamp;                                                   //0xac
    USHORT PartitionId;                                                     //0xae
    ULONGLONG SelfmapLock;                                                  //0xb0
    volatile struct _MMSUPPORT_FLAGS Flags;                                 //0xb8
    volatile ULONG InterlockedFlags;                                        //0xbc
};

//0x80 bytes (sizeof)
struct _MMSUPPORT_SHARED
{
    VOID* WorkingSetLockArray;                                              //0x0
    ULONGLONG ReleasedCommitDebt;                                           //0x8
    ULONGLONG ResetPagesRepurposedCount;                                    //0x10
    VOID* WsSwapSupport;                                                    //0x18
    VOID* CommitReleaseContext;                                             //0x20
    VOID* AccessLog;                                                        //0x28
    volatile ULONGLONG ChargedWslePages;                                    //0x30
    volatile ULONGLONG ActualWslePages;                                     //0x38
    volatile LONG WorkingSetCoreLock;                                       //0x40
    VOID* ShadowMapping;                                                    //0x48
};

//0x140 bytes (sizeof)
struct _MMSUPPORT_FULL
{
    struct _MMSUPPORT_INSTANCE Instance;                                    //0x0
    struct _MMSUPPORT_SHARED Shared;                                        //0xc0
};

//0x20 bytes (sizeof)
struct _ALPC_PROCESS_CONTEXT
{
    struct _EX_PUSH_LOCK Lock;                                              //0x0
    struct _LIST_ENTRY ViewListHead;                                        //0x8
    volatile ULONGLONG PagedPoolQuotaCache;                                 //0x18
};

//0x1 bytes (sizeof)
struct _PS_PROTECTION
{
    union
    {
        UCHAR Level;                                                        //0x0
        struct
        {
            UCHAR Type : 3;                                                   //0x0
            UCHAR Audit : 1;                                                  //0x0
            UCHAR Signer : 4;                                                 //0x0
        };
    };
};

//0x8 bytes (sizeof)
union _PS_INTERLOCKED_TIMER_DELAY_VALUES
{
    ULONGLONG DelayMs : 30;                                                   //0x0
    ULONGLONG CoalescingWindowMs : 30;                                        //0x0
    ULONGLONG Reserved : 1;                                                   //0x0
    ULONGLONG NewTimerWheel : 1;                                              //0x0
    ULONGLONG Retry : 1;                                                      //0x0
    ULONGLONG Locked : 1;                                                     //0x0
    ULONGLONG All;                                                          //0x0
};

//0x8 bytes (sizeof)
struct _JOBOBJECT_WAKE_FILTER
{
    ULONG HighEdgeFilter;                                                   //0x0
    ULONG LowEdgeFilter;                                                    //0x4
};

//0x30 bytes (sizeof)
struct _PS_PROCESS_WAKE_INFORMATION
{
    ULONGLONG NotificationChannel;                                          //0x0
    ULONG WakeCounters[7];                                                  //0x8
    struct _JOBOBJECT_WAKE_FILTER WakeFilter;                               //0x24
    ULONG NoWakeCounter;                                                    //0x2c
};

//0x10 bytes (sizeof)
struct _PS_DYNAMIC_ENFORCED_ADDRESS_RANGES
{
    struct _RTL_AVL_TREE Tree;                                              //0x0
    struct _EX_PUSH_LOCK Lock;                                              //0x8
};

//0x8 bytes (sizeof)
union _PS_CLIENT_SECURITY_CONTEXT
{
    ULONGLONG ImpersonationData;                                            //0x0
    VOID* ImpersonationToken;                                               //0x0
    ULONGLONG ImpersonationLevel : 2;                                         //0x0
    ULONGLONG EffectiveOnly : 1;                                              //0x0
};

//0x8 bytes (sizeof)
struct _PSP_SYSCALL_PROVIDER_DISPATCH_CONTEXT
{
    ULONG Level;                                                            //0x0
    ULONG Slot;                                                             //0x4
};

//0x2 bytes (sizeof)
union _PROCESS_EXECUTION_TRANSITION
{
    volatile SHORT TransitionState;                                         //0x0
    USHORT InProgress : 1;                                                    //0x0
    USHORT Reserved : 7;                                                      //0x0
};

//0x1 bytes (sizeof)
union _PROCESS_EXECUTION_STATE
{
    CHAR State;                                                             //0x0
    UCHAR ProcessFrozen : 1;                                                  //0x0
    UCHAR ProcessSwapped : 1;                                                 //0x0
    UCHAR ProcessGraphicsFreezeOptimized : 1;                                 //0x0
    UCHAR Reserved : 5;                                                       //0x0
};

//0x4 bytes (sizeof)
union _PROCESS_EXECUTION
{
    volatile LONG State;                                                    //0x0
    struct
    {
        volatile union _PROCESS_EXECUTION_TRANSITION Transition;             //0x0
        union _PROCESS_EXECUTION_STATE Current;                             //0x2
    };
    union _PROCESS_EXECUTION_STATE Requested;                               //0x3
};

//0x58 bytes (sizeof)
struct _PEB_LDR_DATA
{
    ULONG Length;                                                           //0x0
    UCHAR Initialized;                                                      //0x4
    VOID* SsHandle;                                                         //0x8
    struct _LIST_ENTRY InLoadOrderModuleList;                               //0x10
    struct _LIST_ENTRY InMemoryOrderModuleList;                             //0x20
    struct _LIST_ENTRY InInitializationOrderModuleList;                     //0x30
    VOID* EntryInProgress;                                                  //0x40
    UCHAR ShutdownInProgress;                                               //0x48
    VOID* ShutdownThreadId;                                                 //0x50
};

//0x18 bytes (sizeof)
struct _CURDIR
{
    struct _UNICODE_STRING DosPath;                                         //0x0
    VOID* Handle;                                                           //0x10
};

//0x18 bytes (sizeof)
struct _RTL_DRIVE_LETTER_CURDIR
{
    USHORT Flags;                                                           //0x0
    USHORT Length;                                                          //0x2
    ULONG TimeStamp;                                                        //0x4
    struct _STRING DosPath;                                                 //0x8
};

//0x448 bytes (sizeof)
struct _RTL_USER_PROCESS_PARAMETERS
{
    ULONG MaximumLength;                                                    //0x0
    ULONG Length;                                                           //0x4
    ULONG Flags;                                                            //0x8
    ULONG DebugFlags;                                                       //0xc
    VOID* ConsoleHandle;                                                    //0x10
    ULONG ConsoleFlags;                                                     //0x18
    VOID* StandardInput;                                                    //0x20
    VOID* StandardOutput;                                                   //0x28
    VOID* StandardError;                                                    //0x30
    struct _CURDIR CurrentDirectory;                                        //0x38
    struct _UNICODE_STRING DllPath;                                         //0x50
    struct _UNICODE_STRING ImagePathName;                                   //0x60
    struct _UNICODE_STRING CommandLine;                                     //0x70
    VOID* Environment;                                                      //0x80
    ULONG StartingX;                                                        //0x88
    ULONG StartingY;                                                        //0x8c
    ULONG CountX;                                                           //0x90
    ULONG CountY;                                                           //0x94
    ULONG CountCharsX;                                                      //0x98
    ULONG CountCharsY;                                                      //0x9c
    ULONG FillAttribute;                                                    //0xa0
    ULONG WindowFlags;                                                      //0xa4
    ULONG ShowWindowFlags;                                                  //0xa8
    struct _UNICODE_STRING WindowTitle;                                     //0xb0
    struct _UNICODE_STRING DesktopInfo;                                     //0xc0
    struct _UNICODE_STRING ShellInfo;                                       //0xd0
    struct _UNICODE_STRING RuntimeData;                                     //0xe0
    struct _RTL_DRIVE_LETTER_CURDIR CurrentDirectores[32];                  //0xf0
    ULONGLONG EnvironmentSize;                                              //0x3f0
    ULONGLONG EnvironmentVersion;                                           //0x3f8
    VOID* PackageDependencyData;                                            //0x400
    ULONG ProcessGroupId;                                                   //0x408
    ULONG LoaderThreads;                                                    //0x40c
    struct _UNICODE_STRING RedirectionDllName;                              //0x410
    struct _UNICODE_STRING HeapPartitionName;                               //0x420
    ULONGLONG* DefaultThreadpoolCpuSetMasks;                                //0x430
    ULONG DefaultThreadpoolCpuSetMaskCount;                                 //0x438
    ULONG DefaultThreadpoolThreadMaximum;                                   //0x43c
    ULONG HeapMemoryTypeMask;                                               //0x440
};

//0x138 bytes (sizeof)
struct _LDR_DATA_TABLE_ENTRY
{
    struct _LIST_ENTRY InLoadOrderLinks;                                    //0x0
    struct _LIST_ENTRY InMemoryOrderLinks;                                  //0x10
    struct _LIST_ENTRY InInitializationOrderLinks;                          //0x20
    VOID* DllBase;                                                          //0x30
    VOID* EntryPoint;                                                       //0x38
    ULONG SizeOfImage;                                                      //0x40
    struct _UNICODE_STRING FullDllName;                                     //0x48
    struct _UNICODE_STRING BaseDllName;                                     //0x58
    union
    {
        UCHAR FlagGroup[4];                                                 //0x68
        ULONG Flags;                                                        //0x68
        struct
        {
            ULONG PackagedBinary : 1;                                         //0x68
            ULONG MarkedForRemoval : 1;                                       //0x68
            ULONG ImageDll : 1;                                               //0x68
            ULONG LoadNotificationsSent : 1;                                  //0x68
            ULONG TelemetryEntryProcessed : 1;                                //0x68
            ULONG ProcessStaticImport : 1;                                    //0x68
            ULONG InLegacyLists : 1;                                          //0x68
            ULONG InIndexes : 1;                                              //0x68
            ULONG ShimDll : 1;                                                //0x68
            ULONG InExceptionTable : 1;                                       //0x68
            ULONG VerifierProvider : 1;                                       //0x68
            ULONG ShimEngineCalloutSent : 1;                                  //0x68
            ULONG LoadInProgress : 1;                                         //0x68
            ULONG LoadConfigProcessed : 1;                                    //0x68
            ULONG EntryProcessed : 1;                                         //0x68
            ULONG ProtectDelayLoad : 1;                                       //0x68
            ULONG AuxIatCopyPrivate : 1;                                      //0x68
            ULONG ReservedFlags3 : 1;                                         //0x68
            ULONG DontCallForThreads : 1;                                     //0x68
            ULONG ProcessAttachCalled : 1;                                    //0x68
            ULONG ProcessAttachFailed : 1;                                    //0x68
            ULONG ScpInExceptionTable : 1;                                    //0x68
            ULONG CorImage : 1;                                               //0x68
            ULONG DontRelocate : 1;                                           //0x68
            ULONG CorILOnly : 1;                                              //0x68
            ULONG ChpeImage : 1;                                              //0x68
            ULONG ChpeEmulatorImage : 1;                                      //0x68
            ULONG ReservedFlags5 : 1;                                         //0x68
            ULONG Redirected : 1;                                             //0x68
            ULONG ReservedFlags6 : 2;                                         //0x68
            ULONG CompatDatabaseProcessed : 1;                                //0x68
        };
    };
    USHORT ObsoleteLoadCount;                                               //0x6c
    USHORT TlsIndex;                                                        //0x6e
    struct _LIST_ENTRY HashLinks;                                           //0x70
    ULONG TimeDateStamp;                                                    //0x80
    struct _ACTIVATION_CONTEXT* EntryPointActivationContext;                //0x88
    VOID* Lock;                                                             //0x90
    struct _LDR_DDAG_NODE* DdagNode;                                        //0x98
    struct _LIST_ENTRY NodeModuleLink;                                      //0xa0
    struct _LDRP_LOAD_CONTEXT* LoadContext;                                 //0xb0
    VOID* ParentDllBase;                                                    //0xb8
    VOID* SwitchBackContext;                                                //0xc0
    struct _RTL_BALANCED_NODE BaseAddressIndexNode;                         //0xc8
    struct _RTL_BALANCED_NODE MappingInfoIndexNode;                         //0xe0
    ULONGLONG OriginalBase;                                                 //0xf8
    union _LARGE_INTEGER LoadTime;                                          //0x100
    ULONG BaseNameHashValue;                                                //0x108
    enum _LDR_DLL_LOAD_REASON LoadReason;                                   //0x10c
    ULONG ImplicitPathOptions;                                              //0x110
    ULONG ReferenceCount;                                                   //0x114
    ULONG DependentLoadFlags;                                               //0x118
    UCHAR SigningLevel;                                                     //0x11c
    ULONG CheckSum;                                                         //0x120
    VOID* ActivePatchImageBase;                                             //0x128
    enum _LDR_HOT_PATCH_STATE HotPatchState;                                //0x130
};

// minimal PEB: layout is correct up through ProcessParameters
typedef struct _PEB
{
    UCHAR   InheritedAddressSpace;        // 0x0
    UCHAR   ReadImageFileExecOptions;     // 0x1
    UCHAR   BeingDebugged;                // 0x2
    UCHAR   BitField;                     // 0x3   (same union as in full PEB)
    UCHAR   Padding0[4];                  // 0x4–0x7
    PVOID   Mutant;                       // 0x8
    PVOID   ImageBaseAddress;             // 0x10
    _PEB_LDR_DATA* Ldr;                    // 0x18
    _RTL_USER_PROCESS_PARAMETERS* ProcessParameters; // 0x20
} PEB, * PPEB;

//0x840 bytes (sizeof)
struct _EPROCESS
{
    struct _KPROCESS Pcb;                                                   //0x0
    struct _EX_PUSH_LOCK ProcessLock;                                       //0x1c8
    VOID* UniqueProcessId;                                                  //0x1d0
    struct _LIST_ENTRY ActiveProcessLinks;                                  //0x1d8
    struct _EX_RUNDOWN_REF RundownProtect;                                  //0x1e8
    union
    {
        ULONG Flags2;                                                       //0x1f0
        struct
        {
            ULONG JobNotReallyActive : 1;                                     //0x1f0
            ULONG AccountingFolded : 1;                                       //0x1f0
            ULONG NewProcessReported : 1;                                     //0x1f0
            ULONG ExitProcessReported : 1;                                    //0x1f0
            ULONG ReportCommitChanges : 1;                                    //0x1f0
            ULONG LastReportMemory : 1;                                       //0x1f0
            ULONG ForceWakeCharge : 1;                                        //0x1f0
            ULONG CrossSessionCreate : 1;                                     //0x1f0
            ULONG NeedsHandleRundown : 1;                                     //0x1f0
            ULONG RefTraceEnabled : 1;                                        //0x1f0
            ULONG PicoCreated : 1;                                            //0x1f0
            ULONG EmptyJobEvaluated : 1;                                      //0x1f0
            ULONG DefaultPagePriority : 3;                                    //0x1f0
            ULONG PrimaryTokenFrozen : 1;                                     //0x1f0
            ULONG ProcessVerifierTarget : 1;                                  //0x1f0
            ULONG RestrictSetThreadContext : 1;                               //0x1f0
            ULONG AffinityPermanent : 1;                                      //0x1f0
            ULONG AffinityUpdateEnable : 1;                                   //0x1f0
            ULONG PropagateNode : 1;                                          //0x1f0
            ULONG ExplicitAffinity : 1;                                       //0x1f0
            ULONG Flags2Available1 : 2;                                       //0x1f0
            ULONG EnableReadVmLogging : 1;                                    //0x1f0
            ULONG EnableWriteVmLogging : 1;                                   //0x1f0
            ULONG FatalAccessTerminationRequested : 1;                        //0x1f0
            ULONG DisableSystemAllowedCpuSet : 1;                             //0x1f0
            ULONG Flags2Available2 : 3;                                       //0x1f0
            ULONG InPrivate : 1;                                              //0x1f0
        };
    };
    union
    {
        ULONG Flags;                                                        //0x1f4
        struct
        {
            ULONG CreateReported : 1;                                         //0x1f4
            ULONG NoDebugInherit : 1;                                         //0x1f4
            ULONG ProcessExiting : 1;                                         //0x1f4
            ULONG ProcessDelete : 1;                                          //0x1f4
            ULONG ManageExecutableMemoryWrites : 1;                           //0x1f4
            ULONG VmDeleted : 1;                                              //0x1f4
            ULONG OutswapEnabled : 1;                                         //0x1f4
            ULONG Outswapped : 1;                                             //0x1f4
            ULONG FailFastOnCommitFail : 1;                                   //0x1f4
            ULONG Wow64VaSpace4Gb : 1;                                        //0x1f4
            ULONG AddressSpaceInitialized : 2;                                //0x1f4
            ULONG SetTimerResolution : 1;                                     //0x1f4
            ULONG BreakOnTermination : 1;                                     //0x1f4
            ULONG DeprioritizeViews : 1;                                      //0x1f4
            ULONG WriteWatch : 1;                                             //0x1f4
            ULONG ProcessInSession : 1;                                       //0x1f4
            ULONG OverrideAddressSpace : 1;                                   //0x1f4
            ULONG HasAddressSpace : 1;                                        //0x1f4
            ULONG LaunchPrefetched : 1;                                       //0x1f4
            ULONG Reserved : 1;                                               //0x1f4
            ULONG VmTopDown : 1;                                              //0x1f4
            ULONG ImageNotifyDone : 1;                                        //0x1f4
            ULONG PdeUpdateNeeded : 1;                                        //0x1f4
            ULONG VdmAllowed : 1;                                             //0x1f4
            ULONG ProcessRundown : 1;                                         //0x1f4
            ULONG ProcessInserted : 1;                                        //0x1f4
            ULONG DefaultIoPriority : 3;                                      //0x1f4
            ULONG ProcessSelfDelete : 1;                                      //0x1f4
            ULONG SetTimerResolutionLink : 1;                                 //0x1f4
        };
    };
    union _LARGE_INTEGER CreateTime;                                        //0x1f8
    ULONGLONG ProcessQuotaUsage[2];                                         //0x200
    ULONGLONG ProcessQuotaPeak[2];                                          //0x210
    ULONGLONG PeakVirtualSize;                                              //0x220
    ULONGLONG VirtualSize;                                                  //0x228
    struct _LIST_ENTRY SessionProcessLinks;                                 //0x230
    union
    {
        VOID* ExceptionPortData;                                            //0x240
        ULONGLONG ExceptionPortValue;                                       //0x240
        ULONGLONG ExceptionPortState : 3;                                     //0x240
    };
    struct _EX_FAST_REF Token;                                              //0x248
    ULONGLONG MmReserved;                                                   //0x250
    struct _EX_PUSH_LOCK AddressCreationLock;                               //0x258
    struct _EX_PUSH_LOCK PageTableCommitmentLock;                           //0x260
    struct _ETHREAD* RotateInProgress;                                      //0x268
    struct _ETHREAD* ForkInProgress;                                        //0x270
    struct _EJOB* volatile CommitChargeJob;                                 //0x278
    struct _RTL_AVL_TREE CloneRoot;                                         //0x280
    volatile ULONGLONG NumberOfPrivatePages;                                //0x288
    volatile ULONGLONG NumberOfLockedPages;                                 //0x290
    VOID* Win32Process;                                                     //0x298
    struct _EJOB* volatile Job;                                             //0x2a0
    VOID* SectionObject;                                                    //0x2a8
    VOID* SectionBaseAddress;                                               //0x2b0
    ULONG Cookie;                                                           //0x2b8
    struct _PAGEFAULT_HISTORY* WorkingSetWatch;                             //0x2c0
    VOID* Win32WindowStation;                                               //0x2c8
    VOID* InheritedFromUniqueProcessId;                                     //0x2d0
    volatile ULONGLONG OwnerProcessId;                                      //0x2d8
    struct _PEB* Peb;                                                       //0x2e0
    struct _PSP_SESSION_SPACE* Session;                                     //0x2e8
    VOID* Spare1;                                                           //0x2f0
    struct _EPROCESS_QUOTA_BLOCK* QuotaBlock;                               //0x2f8
    struct _HANDLE_TABLE* ObjectTable;                                      //0x300
    VOID* DebugPort;                                                        //0x308
    struct _EWOW64PROCESS* WoW64Process;                                    //0x310
    struct _EX_FAST_REF DeviceMap;                                          //0x318
    VOID* EtwDataSource;                                                    //0x320
    ULONGLONG PageDirectoryPte;                                             //0x328
    struct _FILE_OBJECT* ImageFilePointer;                                  //0x330
    UCHAR ImageFileName[15];                                                //0x338
    UCHAR PriorityClass;                                                    //0x347
    VOID* SecurityPort;                                                     //0x348
    struct _SE_AUDIT_PROCESS_CREATION_INFO SeAuditProcessCreationInfo;      //0x350
    struct _LIST_ENTRY JobLinks;                                            //0x358
    VOID* HighestUserAddress;                                               //0x368
    struct _LIST_ENTRY ThreadListHead;                                      //0x370
    volatile ULONG ActiveThreads;                                           //0x380
    ULONG ImagePathHash;                                                    //0x384
    ULONG DefaultHardErrorProcessing;                                       //0x388
    LONG LastThreadExitStatus;                                              //0x38c
    struct _EX_FAST_REF PrefetchTrace;                                      //0x390
    VOID* LockedPagesList;                                                  //0x398
    union _LARGE_INTEGER ReadOperationCount;                                //0x3a0
    union _LARGE_INTEGER WriteOperationCount;                               //0x3a8
    union _LARGE_INTEGER OtherOperationCount;                               //0x3b0
    union _LARGE_INTEGER ReadTransferCount;                                 //0x3b8
    union _LARGE_INTEGER WriteTransferCount;                                //0x3c0
    union _LARGE_INTEGER OtherTransferCount;                                //0x3c8
    ULONGLONG CommitChargeLimit;                                            //0x3d0
    volatile ULONGLONG CommitCharge;                                        //0x3d8
    volatile ULONGLONG CommitChargePeak;                                    //0x3e0
    struct _MMSUPPORT_FULL Vm;                                              //0x400
    struct _LIST_ENTRY MmProcessLinks;                                      //0x540
    volatile ULONG ModifiedPageCount;                                       //0x550
    LONG ExitStatus;                                                        //0x554
    struct _RTL_AVL_TREE VadRoot;                                           //0x558
    VOID* VadHint;                                                          //0x560
    ULONGLONG VadCount;                                                     //0x568
    volatile ULONGLONG VadPhysicalPages;                                    //0x570
    ULONGLONG VadPhysicalPagesLimit;                                        //0x578
    struct _ALPC_PROCESS_CONTEXT AlpcContext;                               //0x580
    struct _LIST_ENTRY TimerResolutionLink;                                 //0x5a0
    struct _PO_DIAG_STACK_RECORD* TimerResolutionStackRecord;               //0x5b0
    ULONG RequestedTimerResolution;                                         //0x5b8
    ULONG SmallestTimerResolution;                                          //0x5bc
    union _LARGE_INTEGER ExitTime;                                          //0x5c0
    struct _INVERTED_FUNCTION_TABLE_KERNEL_MODE* InvertedFunctionTable;     //0x5c8
    struct _EX_PUSH_LOCK InvertedFunctionTableLock;                         //0x5d0
    ULONG ActiveThreadsHighWatermark;                                       //0x5d8
    ULONG LargePrivateVadCount;                                             //0x5dc
    struct _EX_PUSH_LOCK ThreadListLock;                                    //0x5e0
    VOID* WnfContext;                                                       //0x5e8
    struct _EJOB* ServerSilo;                                               //0x5f0
    UCHAR SignatureLevel;                                                   //0x5f8
    UCHAR SectionSignatureLevel;                                            //0x5f9
    struct _PS_PROTECTION Protection;                                       //0x5fa
    UCHAR HangCount : 3;                                                      //0x5fb
    UCHAR GhostCount : 3;                                                     //0x5fb
    UCHAR PrefilterException : 1;                                             //0x5fb
    union
    {
        ULONG Flags3;                                                       //0x5fc
        struct
        {
            ULONG Minimal : 1;                                                //0x5fc
            ULONG ReplacingPageRoot : 1;                                      //0x5fc
            ULONG Crashed : 1;                                                //0x5fc
            ULONG JobVadsAreTracked : 1;                                      //0x5fc
            ULONG VadTrackingDisabled : 1;                                    //0x5fc
            ULONG AuxiliaryProcess : 1;                                       //0x5fc
            ULONG SubsystemProcess : 1;                                       //0x5fc
            ULONG IndirectCpuSets : 1;                                        //0x5fc
            ULONG RelinquishedCommit : 1;                                     //0x5fc
            ULONG HighGraphicsPriority : 1;                                   //0x5fc
            ULONG CommitFailLogged : 1;                                       //0x5fc
            ULONG ReserveFailLogged : 1;                                      //0x5fc
            ULONG SystemProcess : 1;                                          //0x5fc
            ULONG AllImagesAtBasePristineBase : 1;                            //0x5fc
            ULONG AddressPolicyFrozen : 1;                                    //0x5fc
            ULONG ProcessFirstResume : 1;                                     //0x5fc
            ULONG ForegroundExternal : 1;                                     //0x5fc
            ULONG ForegroundSystem : 1;                                       //0x5fc
            ULONG HighMemoryPriority : 1;                                     //0x5fc
            ULONG EnableProcessSuspendResumeLogging : 1;                      //0x5fc
            ULONG EnableThreadSuspendResumeLogging : 1;                       //0x5fc
            ULONG SecurityDomainChanged : 1;                                  //0x5fc
            ULONG SecurityFreezeComplete : 1;                                 //0x5fc
            ULONG VmProcessorHost : 1;                                        //0x5fc
            ULONG VmProcessorHostTransition : 1;                              //0x5fc
            ULONG AltSyscall : 1;                                             //0x5fc
            ULONG TimerResolutionIgnore : 1;                                  //0x5fc
            ULONG DisallowUserTerminate : 1;                                  //0x5fc
            ULONG EnableProcessRemoteExecProtectVmLogging : 1;                //0x5fc
            ULONG EnableProcessLocalExecProtectVmLogging : 1;                 //0x5fc
            ULONG MemoryCompressionProcess : 1;                               //0x5fc
            ULONG EnableProcessImpersonationLogging : 1;                      //0x5fc
        };
    };
    LONG DeviceAsid;                                                        //0x600
    VOID* SvmData;                                                          //0x608
    struct _EX_PUSH_LOCK SvmProcessLock;                                    //0x610
    ULONGLONG SvmLock;                                                      //0x618
    struct _LIST_ENTRY SvmProcessDeviceListHead;                            //0x620
    ULONGLONG LastFreezeInterruptTime;                                      //0x630
    struct _PROCESS_DISK_COUNTERS* DiskCounters;                            //0x638
    VOID* PicoContext;                                                      //0x640
    VOID* EnclaveTable;                                                     //0x648
    ULONGLONG EnclaveNumber;                                                //0x650
    struct _EX_PUSH_LOCK EnclaveLock;                                       //0x658
    ULONG HighPriorityFaultsAllowed;                                        //0x660
    struct _PO_PROCESS_ENERGY_CONTEXT* EnergyContext;                       //0x668
    VOID* VmContext;                                                        //0x670
    ULONGLONG SequenceNumber;                                               //0x678
    ULONGLONG CreateInterruptTime;                                          //0x680
    ULONGLONG CreateUnbiasedInterruptTime;                                  //0x688
    ULONGLONG TotalUnbiasedFrozenTime;                                      //0x690
    ULONGLONG LastAppStateUpdateTime;                                       //0x698
    ULONGLONG LastAppStateUptime : 61;                                        //0x6a0
    ULONGLONG LastAppState : 3;                                               //0x6a0
    volatile ULONGLONG SharedCommitCharge;                                  //0x6a8
    struct _EX_PUSH_LOCK SharedCommitLock;                                  //0x6b0
    struct _LIST_ENTRY SharedCommitLinks;                                   //0x6b8
    union
    {
        struct
        {
            ULONGLONG AllowedCpuSets;                                       //0x6c8
            ULONGLONG DefaultCpuSets;                                       //0x6d0
        };
        struct
        {
            ULONGLONG* AllowedCpuSetsIndirect;                              //0x6c8
            ULONGLONG* DefaultCpuSetsIndirect;                              //0x6d0
        };
    };
    VOID* DiskIoAttribution;                                                //0x6d8
    VOID* DxgProcess;                                                       //0x6e0
    ULONG Win32KFilterSet;                                                  //0x6e8
    USHORT Machine;                                                         //0x6ec
    UCHAR MmSlabIdentity;                                                   //0x6ee
    UCHAR Spare0;                                                           //0x6ef
    volatile union _PS_INTERLOCKED_TIMER_DELAY_VALUES ProcessTimerDelay;     //0x6f0
    volatile ULONG KTimerSets;                                              //0x6f8
    volatile ULONG KTimer2Sets;                                             //0x6fc
    volatile ULONG ThreadTimerSets;                                         //0x700
    ULONGLONG VirtualTimerListLock;                                         //0x708
    struct _LIST_ENTRY VirtualTimerListHead;                                //0x710
    union
    {
        struct _WNF_STATE_NAME WakeChannel;                                 //0x720
        struct _PS_PROCESS_WAKE_INFORMATION WakeInfo;                       //0x720
    };
    union
    {
        ULONG MitigationFlags;                                              //0x750
        struct
        {
            ULONG ControlFlowGuardEnabled : 1;                                //0x750
            ULONG ControlFlowGuardExportSuppressionEnabled : 1;               //0x750
            ULONG ControlFlowGuardStrict : 1;                                 //0x750
            ULONG DisallowStrippedImages : 1;                                 //0x750
            ULONG ForceRelocateImages : 1;                                    //0x750
            ULONG HighEntropyASLREnabled : 1;                                 //0x750
            ULONG StackRandomizationDisabled : 1;                             //0x750
            ULONG ExtensionPointDisable : 1;                                  //0x750
            ULONG DisableDynamicCode : 1;                                     //0x750
            ULONG DisableDynamicCodeAllowOptOut : 1;                          //0x750
            ULONG DisableDynamicCodeAllowRemoteDowngrade : 1;                 //0x750
            ULONG AuditDisableDynamicCode : 1;                                //0x750
            ULONG DisallowWin32kSystemCalls : 1;                              //0x750
            ULONG AuditDisallowWin32kSystemCalls : 1;                         //0x750
            ULONG EnableFilteredWin32kAPIs : 1;                               //0x750
            ULONG AuditFilteredWin32kAPIs : 1;                                //0x750
            ULONG DisableNonSystemFonts : 1;                                  //0x750
            ULONG AuditNonSystemFontLoading : 1;                              //0x750
            ULONG PreferSystem32Images : 1;                                   //0x750
            ULONG ProhibitRemoteImageMap : 1;                                 //0x750
            ULONG AuditProhibitRemoteImageMap : 1;                            //0x750
            ULONG ProhibitLowILImageMap : 1;                                  //0x750
            ULONG AuditProhibitLowILImageMap : 1;                             //0x750
            ULONG SignatureMitigationOptIn : 1;                               //0x750
            ULONG AuditBlockNonMicrosoftBinaries : 1;                         //0x750
            ULONG AuditBlockNonMicrosoftBinariesAllowStore : 1;               //0x750
            ULONG LoaderIntegrityContinuityEnabled : 1;                       //0x750
            ULONG AuditLoaderIntegrityContinuity : 1;                         //0x750
            ULONG EnableModuleTamperingProtection : 1;                        //0x750
            ULONG EnableModuleTamperingProtectionNoInherit : 1;               //0x750
            ULONG RestrictIndirectBranchPrediction : 1;                       //0x750
            ULONG IsolateSecurityDomain : 1;                                  //0x750
        } MitigationFlagsValues;                                            //0x750
    };
    union
    {
        ULONG MitigationFlags2;                                             //0x754
        struct
        {
            ULONG EnableExportAddressFilter : 1;                              //0x754
            ULONG AuditExportAddressFilter : 1;                               //0x754
            ULONG EnableExportAddressFilterPlus : 1;                          //0x754
            ULONG AuditExportAddressFilterPlus : 1;                           //0x754
            ULONG EnableRopStackPivot : 1;                                    //0x754
            ULONG AuditRopStackPivot : 1;                                     //0x754
            ULONG EnableRopCallerCheck : 1;                                   //0x754
            ULONG AuditRopCallerCheck : 1;                                    //0x754
            ULONG EnableRopSimExec : 1;                                       //0x754
            ULONG AuditRopSimExec : 1;                                        //0x754
            ULONG EnableImportAddressFilter : 1;                              //0x754
            ULONG AuditImportAddressFilter : 1;                               //0x754
            ULONG DisablePageCombine : 1;                                     //0x754
            ULONG SpeculativeStoreBypassDisable : 1;                          //0x754
            ULONG CetUserShadowStacks : 1;                                    //0x754
            ULONG AuditCetUserShadowStacks : 1;                               //0x754
            ULONG AuditCetUserShadowStacksLogged : 1;                         //0x754
            ULONG UserCetSetContextIpValidation : 1;                          //0x754
            ULONG AuditUserCetSetContextIpValidation : 1;                     //0x754
            ULONG AuditUserCetSetContextIpValidationLogged : 1;               //0x754
            ULONG CetUserShadowStacksStrictMode : 1;                          //0x754
            ULONG BlockNonCetBinaries : 1;                                    //0x754
            ULONG BlockNonCetBinariesNonEhcont : 1;                           //0x754
            ULONG AuditBlockNonCetBinaries : 1;                               //0x754
            ULONG AuditBlockNonCetBinariesLogged : 1;                         //0x754
            ULONG XtendedControlFlowGuard_Deprecated : 1;                     //0x754
            ULONG AuditXtendedControlFlowGuard_Deprecated : 1;                //0x754
            ULONG PointerAuthUserIp : 1;                                      //0x754
            ULONG AuditPointerAuthUserIp : 1;                                 //0x754
            ULONG AuditPointerAuthUserIpLogged : 1;                           //0x754
            ULONG CetDynamicApisOutOfProcOnly : 1;                            //0x754
            ULONG UserCetSetContextIpValidationRelaxedMode : 1;               //0x754
        } MitigationFlags2Values;                                           //0x754
    };
    VOID* PartitionObject;                                                  //0x758
    ULONGLONG SecurityDomain;                                               //0x760
    ULONGLONG ParentSecurityDomain;                                         //0x768
    VOID* CoverageSamplerContext;                                           //0x770
    VOID* MmHotPatchContext;                                                //0x778
    struct _RTL_AVL_TREE DynamicEHContinuationTargetsTree;                  //0x780
    struct _EX_PUSH_LOCK DynamicEHContinuationTargetsLock;                  //0x788
    struct _PS_DYNAMIC_ENFORCED_ADDRESS_RANGES DynamicEnforcedCetCompatibleRanges; //0x790
    ULONG DisabledComponentFlags;                                           //0x7a0
    volatile LONG PageCombineSequence;                                      //0x7a4
    struct _EX_PUSH_LOCK EnableOptionalXStateFeaturesLock;                  //0x7a8
    ULONG* volatile PathRedirectionHashes;                                  //0x7b0
    struct _PS_SYSCALL_PROVIDER* SyscallProvider;                           //0x7b8
    struct _LIST_ENTRY SyscallProviderProcessLinks;                         //0x7c0
    struct _PSP_SYSCALL_PROVIDER_DISPATCH_CONTEXT SyscallProviderDispatchContext; //0x7d0
    union
    {
        ULONG MitigationFlags3;                                             //0x7d8
        struct
        {
            ULONG RestrictCoreSharing : 1;                                    //0x7d8
            ULONG DisallowFsctlSystemCalls : 1;                               //0x7d8
            ULONG AuditDisallowFsctlSystemCalls : 1;                          //0x7d8
            ULONG MitigationFlags3Spare : 29;                                 //0x7d8
        } MitigationFlags3Values;                                           //0x7d8
    };
    union
    {
        ULONG Flags4;                                                       //0x7dc
        struct
        {
            ULONG ThreadWasActive : 1;                                        //0x7dc
            ULONG MinimalTerminate : 1;                                       //0x7dc
            ULONG ImageExpansionDisable : 1;                                  //0x7dc
            ULONG SessionFirstProcess : 1;                                    //0x7dc
        };
    };
    union
    {
        ULONG SyscallUsage;                                                 //0x7e0
        struct
        {
            ULONG SystemModuleInformation : 1;                                //0x7e0
            ULONG SystemModuleInformationEx : 1;                              //0x7e0
            ULONG SystemLocksInformation : 1;                                 //0x7e0
            ULONG SystemStackTraceInformation : 1;                            //0x7e0
            ULONG SystemHandleInformation : 1;                                //0x7e0
            ULONG SystemExtendedHandleInformation : 1;                        //0x7e0
            ULONG SystemObjectInformation : 1;                                //0x7e0
            ULONG SystemBigPoolInformation : 1;                               //0x7e0
            ULONG SystemExtendedProcessInformation : 1;                       //0x7e0
            ULONG SystemSessionProcessInformation : 1;                        //0x7e0
            ULONG SystemMemoryTopologyInformation : 1;                        //0x7e0
            ULONG SystemMemoryChannelInformation : 1;                         //0x7e0
            ULONG SystemUnused : 1;                                           //0x7e0
            ULONG SystemPlatformBinaryInformation : 1;                        //0x7e0
            ULONG SystemFirmwareTableInformation : 1;                         //0x7e0
            ULONG SystemBootMetadataInformation : 1;                          //0x7e0
            ULONG SystemWheaIpmiHardwareInformation : 1;                      //0x7e0
            ULONG SystemSuperfetchPrefetch : 1;                               //0x7e0
            ULONG SystemSuperfetchPfnQuery : 1;                               //0x7e0
            ULONG SystemSuperfetchPrivSourceQuery : 1;                        //0x7e0
            ULONG SystemSuperfetchMemoryListQuery : 1;                        //0x7e0
            ULONG SystemSuperfetchMemoryRangesQuery : 1;                      //0x7e0
            ULONG SystemSuperfetchPfnSetPriority : 1;                         //0x7e0
            ULONG SystemSuperfetchMovePages : 1;                              //0x7e0
            ULONG SystemSuperfetchPfnSetPageHeat : 1;                         //0x7e0
            ULONG SysDbgGetTriageDump : 1;                                    //0x7e0
            ULONG SysDbgGetLiveKernelDump : 1;                                //0x7e0
            ULONG SyscallUsageValuesSpare : 5;                                //0x7e0
        } SyscallUsageValues;                                               //0x7e0
    };
    LONG SupervisorDeviceAsid;                                              //0x7e4
    VOID* SupervisorSvmData;                                                //0x7e8
    struct _PROCESS_NETWORK_COUNTERS* NetworkCounters;                      //0x7f0
    union _PROCESS_EXECUTION Execution;                                     //0x7f8
    VOID* ThreadIndexTable;                                                 //0x800
    struct _LIST_ENTRY FreezeWorkLinks;                                     //0x808
};

//0x10 bytes (sizeof)
union _RTL_THREAD_RNG_STATE
{
    ULONGLONG State64[2];                                                   //0x0
    ULONG State32[4];                                                       //0x0
};

//0x1 bytes (sizeof)
union _KWAIT_STATUS_REGISTER
{
    UCHAR Flags;                                                            //0x0
    UCHAR State : 3;                                                          //0x0
    UCHAR Affinity : 1;                                                       //0x0
    UCHAR Priority : 1;                                                       //0x0
    UCHAR Apc : 1;                                                            //0x0
    UCHAR UserApc : 1;                                                        //0x0
    UCHAR Alert : 1;                                                          //0x0
};

//0x30 bytes (sizeof)
struct _KAPC_STATE
{
    struct _LIST_ENTRY ApcListHead[2];                                      //0x0
    struct _KPROCESS* Process;                                              //0x20
    union
    {
        UCHAR InProgressFlags;                                              //0x28
        struct
        {
            UCHAR KernelApcInProgress : 1;                                    //0x28
            UCHAR SpecialApcInProgress : 1;                                   //0x28
        };
    };
    UCHAR KernelApcPending;                                                 //0x29
    union
    {
        UCHAR UserApcPendingAll;                                            //0x2a
        struct
        {
            UCHAR SpecialUserApcPending : 1;                                  //0x2a
            UCHAR UserApcPending : 1;                                         //0x2a
        };
    };
};

//0x8 bytes (sizeof)
union _KERNEL_SHADOW_STACK_LIMIT
{
    ULONGLONG AllFields;                                                    //0x0
    ULONGLONG ShadowStackType : 3;                                            //0x0
    ULONGLONG Unused : 9;                                                     //0x0
    ULONGLONG ShadowStackLimitPfn : 52;                                       //0x0
};

//0x4c0 bytes (sizeof)
struct _KTHREAD
{
    struct _DISPATCHER_HEADER Header;                                       //0x0
    VOID* SListFaultAddress;                                                //0x18
    ULONGLONG QuantumTarget;                                                //0x20
    VOID* InitialStack;                                                     //0x28
    VOID* volatile StackLimit;                                              //0x30
    VOID* StackBase;                                                        //0x38
    ULONGLONG ThreadLock;                                                   //0x40
    volatile ULONGLONG CycleTime;                                           //0x48
    ULONG CurrentRunTime;                                                   //0x50
    ULONG ExpectedRunTime;                                                  //0x54
    VOID* KernelStack;                                                      //0x58
    struct _XSAVE_FORMAT* StateSaveArea;                                    //0x60
    struct _KSCHEDULING_GROUP* volatile SchedulingGroup;                    //0x68
    union _KWAIT_STATUS_REGISTER WaitRegister;                              //0x70
    volatile UCHAR Running;                                                 //0x71
    UCHAR Alerted[2];                                                       //0x72
    union
    {
        struct
        {
            ULONG AutoBoostActive : 1;                                        //0x74
            ULONG ReadyTransition : 1;                                        //0x74
            ULONG WaitNext : 1;                                               //0x74
            ULONG SystemAffinityActive : 1;                                   //0x74
            ULONG Alertable : 1;                                              //0x74
            ULONG Reserved1 : 1;                                              //0x74
            ULONG ApcInterruptRequest : 1;                                    //0x74
            ULONG QuantumEndMigrate : 1;                                      //0x74
            ULONG SecureThread : 1;                                           //0x74
            ULONG TimerActive : 1;                                            //0x74
            ULONG SystemThread : 1;                                           //0x74
            ULONG ProcessDetachActive : 1;                                    //0x74
            ULONG Reserved2 : 1;                                              //0x74
            ULONG ScbReadyQueue : 1;                                          //0x74
            ULONG ApcQueueable : 1;                                           //0x74
            ULONG Reserved3 : 1;                                              //0x74
            ULONG WaitNextClearWobPriorityFloor : 1;                          //0x74
            ULONG TimerSuspended : 1;                                         //0x74
            ULONG SuspendedWaitMode : 1;                                      //0x74
            ULONG SuspendSchedulerApcWait : 1;                                //0x74
            ULONG CetUserShadowStack : 1;                                     //0x74
            ULONG BypassProcessFreeze : 1;                                    //0x74
            ULONG CetKernelShadowStack : 1;                                   //0x74
            ULONG StateSaveAreaDecoupled : 1;                                 //0x74
            ULONG Reserved : 8;                                               //0x74
        };
        LONG MiscFlags;                                                     //0x74
    };
    union
    {
        struct
        {
            ULONG UserIdealProcessorFixed : 1;                                //0x78
            ULONG IsolationWidth : 1;                                         //0x78
            ULONG AutoAlignment : 1;                                          //0x78
            ULONG DisableBoost : 1;                                           //0x78
            ULONG AlertedByThreadId : 1;                                      //0x78
            ULONG QuantumDonation : 1;                                        //0x78
            ULONG EnableStackSwap : 1;                                        //0x78
            ULONG GuiThread : 1;                                              //0x78
            ULONG DisableQuantum : 1;                                         //0x78
            ULONG ChargeOnlySchedulingGroup : 1;                              //0x78
            ULONG DeferPreemption : 1;                                        //0x78
            ULONG QueueDeferPreemption : 1;                                   //0x78
            ULONG ForceDeferSchedule : 1;                                     //0x78
            ULONG SharedReadyQueueAffinity : 1;                               //0x78
            ULONG FreezeCount : 1;                                            //0x78
            ULONG TerminationApcRequest : 1;                                  //0x78
            ULONG AutoBoostEntriesExhausted : 1;                              //0x78
            ULONG KernelStackResident : 1;                                    //0x78
            ULONG TerminateRequestReason : 2;                                 //0x78
            ULONG ProcessStackCountDecremented : 1;                           //0x78
            ULONG RestrictedGuiThread : 1;                                    //0x78
            ULONG VpBackingThread : 1;                                        //0x78
            ULONG EtwStackTraceCrimsonApcDisabled : 1;                        //0x78
            ULONG EtwStackTraceApcInserted : 8;                               //0x78
        };
        volatile LONG ThreadFlags;                                          //0x78
    };
    volatile UCHAR Tag;                                                     //0x7c
    union
    {
        struct
        {
            UCHAR CalloutActive : 1;                                          //0x7d
            UCHAR ReservedStackInUse : 1;                                     //0x7d
            UCHAR UserStackWalkActive : 1;                                    //0x7d
            UCHAR SameThreadTransientFlagsReserved : 5;                       //0x7d
        };
        CHAR SameThreadTransientFlags;                                      //0x7d
    };
    union
    {
        struct
        {
            UCHAR RunningNonRetpolineCode : 1;                                //0x7e
            UCHAR SpecCtrlSpare : 7;                                          //0x7e
        };
        UCHAR SpecCtrl;                                                     //0x7e
    };
    ULONG SystemCallNumber;                                                 //0x80
    ULONG ReadyTime;                                                        //0x84
    VOID* FirstArgument;                                                    //0x88
    struct _KTRAP_FRAME* TrapFrame;                                         //0x90
    union
    {
        struct _KAPC_STATE ApcState;                                        //0x98
        struct
        {
            UCHAR ApcStateFill[43];                                         //0x98
            CHAR Priority;                                                  //0xc3
            ULONG UserIdealProcessor;                                       //0xc4
        };
    };
    volatile LONGLONG WaitStatus;                                           //0xc8
    struct _KWAIT_BLOCK* WaitBlockList;                                     //0xd0
    union
    {
        struct _LIST_ENTRY WaitListEntry;                                   //0xd8
        struct _SINGLE_LIST_ENTRY SwapListEntry;                            //0xd8
    };
    struct _DISPATCHER_HEADER* volatile Queue;                              //0xe8
    VOID* Teb;                                                              //0xf0
    ULONGLONG RelativeTimerBias;                                            //0xf8
    struct _KTIMER Timer;                                                   //0x100
    union
    {
        struct _KWAIT_BLOCK WaitBlock[4];                                   //0x140
        struct
        {
            UCHAR WaitBlockFill4[20];                                       //0x140
            ULONG ContextSwitches;                                          //0x154
        };
        struct
        {
            UCHAR WaitBlockFill5[68];                                       //0x140
            volatile UCHAR State;                                           //0x184
            CHAR Spare13;                                                   //0x185
            UCHAR WaitIrql;                                                 //0x186
            CHAR WaitMode;                                                  //0x187
        };
        struct
        {
            UCHAR WaitBlockFill6[116];                                      //0x140
            ULONG WaitTime;                                                 //0x1b4
        };
        struct
        {
            UCHAR WaitBlockFill7[164];                                      //0x140
            union
            {
                struct
                {
                    SHORT KernelApcDisable;                                 //0x1e4
                    SHORT SpecialApcDisable;                                //0x1e6
                };
                ULONG CombinedApcDisable;                                   //0x1e4
            };
        };
        struct
        {
            UCHAR WaitBlockFill8[40];                                       //0x140
            struct _KTHREAD_COUNTERS* ThreadCounters;                       //0x168
        };
        struct
        {
            UCHAR WaitBlockFill9[88];                                       //0x140
            struct _XSTATE_SAVE* XStateSave;                                //0x198
        };
        struct
        {
            UCHAR WaitBlockFill10[136];                                     //0x140
            VOID* volatile Win32Thread;                                     //0x1c8
        };
        struct
        {
            UCHAR WaitBlockFill11[176];                                     //0x140
            ULONGLONG Spare18;                                              //0x1f0
            ULONGLONG LastXStateSaveDebugInfo;                              //0x1f8
        };
    };
    union
    {
        volatile LONG ThreadFlags2;                                         //0x200
        struct
        {
            ULONG DisableKasan : 1;                                           //0x200
            ULONG AbContextSwitchState : 1;                                   //0x200
            ULONG ThreadFlags2Reserved : 30;                                  //0x200
        };
    };
    volatile UCHAR BamQosLevel;                                             //0x204
    UCHAR HardwareFeedbackClass;                                            //0x205
    union
    {
        SHORT PriorityDecrement;                                            //0x206
        struct
        {
            USHORT ForegroundBoost : 4;                                       //0x206
            USHORT UnusualBoost : 8;                                          //0x206
        };
    };
    struct _LIST_ENTRY QueueListEntry;                                      //0x208
    union
    {
        volatile ULONG NextProcessor;                                       //0x218
        struct
        {
            ULONG NextProcessorNumber : 31;                                   //0x218
            ULONG SharedReadyQueue : 1;                                       //0x218
        };
    };
    LONG QueuePriority;                                                     //0x21c
    struct _KPROCESS* Process;                                              //0x220
    struct _KAFFINITY_EX* UserAffinity;                                     //0x228
    USHORT UserAffinityPrimaryGroup;                                        //0x230
    CHAR PreviousMode;                                                      //0x232
    CHAR BasePriority;                                                      //0x233
    UCHAR Spare24;                                                          //0x234
    UCHAR Preempted;                                                        //0x235
    UCHAR AdjustReason;                                                     //0x236
    CHAR AdjustIncrement;                                                   //0x237
    ULONGLONG AffinityVersion;                                              //0x238
    struct _KAFFINITY_EX* Affinity;                                         //0x240
    USHORT AffinityPrimaryGroup;                                            //0x248
    UCHAR ApcStateIndex;                                                    //0x24a
    UCHAR WaitBlockCount;                                                   //0x24b
    ULONG IdealProcessor;                                                   //0x24c
    ULONGLONG NpxState;                                                     //0x250
    union
    {
        struct _KAPC_STATE SavedApcState;                                   //0x258
        struct
        {
            UCHAR SavedApcStateFill[43];                                    //0x258
            UCHAR WaitReason;                                               //0x283
            CHAR SuspendCount;                                              //0x284
            CHAR Saturation;                                                //0x285
            USHORT SListFaultCount;                                         //0x286
        };
    };
    union
    {
        struct _KAPC SchedulerApc;                                          //0x288
        struct
        {
            UCHAR SchedulerApcFill1[3];                                     //0x288
            UCHAR QuantumReset;                                             //0x28b
        };
        struct
        {
            UCHAR SchedulerApcFill2[4];                                     //0x288
            ULONG KernelTime;                                               //0x28c
        };
        struct
        {
            UCHAR SchedulerApcFill3[64];                                    //0x288
            struct _KPRCB* volatile WaitPrcb;                               //0x2c8
        };
        struct
        {
            UCHAR SchedulerApcFill4[72];                                    //0x288
            VOID* LegoData;                                                 //0x2d0
        };
        struct
        {
            UCHAR SchedulerApcFill5[83];                                    //0x288
            UCHAR CallbackNestingLevel;                                     //0x2db
            ULONG UserTime;                                                 //0x2dc
        };
    };
    struct _KEVENT SuspendEvent;                                            //0x2e0
    struct _LIST_ENTRY ThreadListEntry;                                     //0x2f8
    struct _LIST_ENTRY MutantListHead;                                      //0x308
    union
    {
        struct
        {
            volatile UCHAR AbWaitEntryCount;                                //0x318
            volatile UCHAR AbOwnedEntryCount;                               //0x319
        };
        volatile USHORT AbEntryCountValue;                                  //0x318
    };
    union
    {
        UCHAR FreezeFlags;                                                  //0x31a
        struct
        {
            UCHAR FreezeCount2 : 1;                                           //0x31a
            UCHAR FreezeNormal : 1;                                           //0x31a
            UCHAR FreezeDeep : 1;                                             //0x31a
        };
    };
    CHAR WobPriority;                                                       //0x31b
    ULONG SecureThreadCookie;                                               //0x31c
    VOID* SchedulerSharedSystemSlot;                                        //0x320
    struct _SINGLE_LIST_ENTRY PropagateBoostsEntry;                         //0x328
    struct _SINGLE_LIST_ENTRY IoSelfBoostsEntry;                            //0x330
    UCHAR PriorityFloorCounts[32];                                          //0x338
    ULONG PriorityFloorSummary;                                             //0x358
    volatile LONG AbCompletedIoBoostCount;                                  //0x35c
    volatile LONG AbCompletedIoQoSBoostCount;                               //0x360
    volatile SHORT KeReferenceCount;                                        //0x364
    CHAR DecayBoost;                                                        //0x366
    UCHAR Spare6;                                                           //0x367
    ULONG ForegroundLossTime;                                               //0x368
    union
    {
        struct _LIST_ENTRY GlobalForegroundListEntry;                       //0x370
        struct
        {
            struct _SINGLE_LIST_ENTRY ForegroundDpcStackListEntry;          //0x370
            ULONGLONG InGlobalForegroundList;                               //0x378
        };
    };
    LONGLONG ReadOperationCount;                                            //0x380
    LONGLONG WriteOperationCount;                                           //0x388
    LONGLONG OtherOperationCount;                                           //0x390
    LONGLONG ReadTransferCount;                                             //0x398
    LONGLONG WriteTransferCount;                                            //0x3a0
    LONGLONG OtherTransferCount;                                            //0x3a8
    struct _KSCB* QueuedScb;                                                //0x3b0
    volatile ULONG ThreadTimerDelay;                                        //0x3b8
    USHORT Spare26;                                                         //0x3bc
    volatile UCHAR PpmPolicy;                                               //0x3be
    UCHAR Spare27;                                                          //0x3bf
    ULONGLONG TracingPrivate[1];                                            //0x3c0
    VOID* SchedulerAssist;                                                  //0x3c8
    VOID* volatile AbWaitObject;                                            //0x3d0
    ULONG ReservedPreviousReadyTimeValue;                                   //0x3d8
    ULONGLONG KernelWaitTime;                                               //0x3e0
    ULONGLONG UserWaitTime;                                                 //0x3e8
    union
    {
        struct _LIST_ENTRY GlobalUpdateVpThreadPriorityListEntry;           //0x3f0
        struct
        {
            struct _SINGLE_LIST_ENTRY UpdateVpThreadPriorityDpcStackListEntry; //0x3f0
            ULONGLONG InGlobalUpdateVpThreadPriorityList;                   //0x3f8
        };
    };
    LONG SchedulerAssistPriorityFloor;                                      //0x400
    LONG RealtimePriorityFloor;                                             //0x404
    VOID* KernelShadowStack;                                                //0x408
    VOID* KernelShadowStackInitial;                                         //0x410
    VOID* KernelShadowStackBase;                                            //0x418
    union _KERNEL_SHADOW_STACK_LIMIT KernelShadowStackLimit;                //0x420
    ULONGLONG ExtendedFeatureDisableMask;                                   //0x428
    ULONGLONG HgsFeedbackStartTime;                                         //0x430
    ULONGLONG HgsFeedbackCycles;                                            //0x438
    ULONG HgsInvalidFeedbackCount;                                          //0x440
    ULONG HgsLowerPerfClassFeedbackCount;                                   //0x444
    ULONG HgsHigherPerfClassFeedbackCount;                                  //0x448
    volatile ULONG ModeHistory;                                             //0x44c
    struct _SINGLE_LIST_ENTRY SystemAffinityTokenListHead;                  //0x450
    VOID* IptSaveArea;                                                      //0x458
    UCHAR ResourceIndex;                                                    //0x460
    volatile UCHAR CoreIsolationReasons;                                    //0x461
    UCHAR BamQosLevelFromAssistPage;                                        //0x462
    UCHAR SecureCallCoreIsolationCount;                                     //0x463
    ULONG SchedulerSharedOffset;                                            //0x464
    struct _KSWAPPABLE_PAGE* SchedulerSharedSwappablePage;                  //0x468
    struct _KLOCK_ENTRIES* KernelAbEntries;                                 //0x470
    struct _KLOCK_ENTRIES* UserAbEntries;                                   //0x478
    ULONGLONG KcsanThread;                                                  //0x480
    ULONG SchedulerAssistYieldCounter;                                      //0x488
    ULONG SchedulerAssistYieldBoostCount;                                   //0x48c
    LONGLONG SchedulerAssistLastYieldBoostTime;                             //0x490
    ULONGLONG Padding[5];                                                   //0x498
};

//*ETHREAD STUFF HERE
//0x798 bytes (sizeof)
struct _ETHREAD
{
    struct _KTHREAD Tcb;                                                    //0x0
    union _LARGE_INTEGER CreateTime;                                        //0x4c0
    union
    {
        union _LARGE_INTEGER ExitTime;                                      //0x4c8
        struct _LIST_ENTRY KeyedWaitChain;                                  //0x4c8
    };
    union
    {
        struct _LIST_ENTRY PostBlockList;                                   //0x4d8
        struct
        {
            VOID* ForwardLinkShadow;                                        //0x4d8
            VOID* StartAddress;                                             //0x4e0
        };
    };
    union
    {
        struct _TERMINATION_PORT* TerminationPort;                          //0x4e8
        struct _ETHREAD* ReaperLink;                                        //0x4e8
        VOID* KeyedWaitValue;                                               //0x4e8
    };
    ULONGLONG ActiveTimerListLock;                                          //0x4f0
    struct _LIST_ENTRY ActiveTimerListHead;                                 //0x4f8
    struct _CLIENT_ID Cid;                                                  //0x508
    union
    {
        struct _KSEMAPHORE KeyedWaitSemaphore;                              //0x518
        struct _KSEMAPHORE AlpcWaitSemaphore;                               //0x518
    };
    union _PS_CLIENT_SECURITY_CONTEXT ClientSecurity;                       //0x538
    struct _LIST_ENTRY IrpList;                                             //0x540
    ULONGLONG TopLevelIrp;                                                  //0x550
    struct _DEVICE_OBJECT* DeviceToVerify;                                  //0x558
    VOID* Win32StartAddress;                                                //0x560
    VOID* ChargeOnlySession;                                                //0x568
    VOID* LegacyPowerObject;                                                //0x570
    struct _LIST_ENTRY ThreadListEntry;                                     //0x578
    struct _EX_RUNDOWN_REF RundownProtect;                                  //0x588
    struct _EX_PUSH_LOCK ThreadLock;                                        //0x590
    ULONG ReadClusterSize;                                                  //0x598
    volatile ULONG MmLockOrdering;                                          //0x59c
    union
    {
        ULONG CrossThreadFlags;                                             //0x5a0
        struct
        {
            ULONG Terminated : 1;                                             //0x5a0
            ULONG ThreadInserted : 1;                                         //0x5a0
            ULONG HideFromDebugger : 1;                                       //0x5a0
            ULONG ActiveImpersonationInfo : 1;                                //0x5a0
            ULONG HardErrorsAreDisabled : 1;                                  //0x5a0
            ULONG BreakOnTermination : 1;                                     //0x5a0
            ULONG SkipCreationMsg : 1;                                        //0x5a0
            ULONG SkipTerminationMsg : 1;                                     //0x5a0
            ULONG CopyTokenOnOpen : 1;                                        //0x5a0
            ULONG ThreadIoPriority : 3;                                       //0x5a0
            ULONG ThreadPagePriority : 3;                                     //0x5a0
            ULONG RundownFail : 1;                                            //0x5a0
            ULONG UmsForceQueueTermination : 1;                               //0x5a0
            ULONG IndirectCpuSets : 1;                                        //0x5a0
            ULONG DisableDynamicCodeOptOut : 1;                               //0x5a0
            ULONG ExplicitCaseSensitivity : 1;                                //0x5a0
            ULONG PicoNotifyExit : 1;                                         //0x5a0
            ULONG DbgWerUserReportActive : 1;                                 //0x5a0
            ULONG ForcedSelfTrimActive : 1;                                   //0x5a0
            ULONG SamplingCoverage : 1;                                       //0x5a0
            ULONG ImpersonationSchedulingGroup : 1;                           //0x5a0
            ULONG ReservedCrossThreadFlags : 7;                               //0x5a0
        };
    };
    union
    {
        ULONG SameThreadPassiveFlags;                                       //0x5a4
        struct
        {
            ULONG ActiveExWorker : 1;                                         //0x5a4
            ULONG MemoryMaker : 1;                                            //0x5a4
            ULONG StoreLockThread : 2;                                        //0x5a4
            ULONG ClonedThread : 1;                                           //0x5a4
            ULONG KeyedEventInUse : 1;                                        //0x5a4
            ULONG SelfTerminate : 1;                                          //0x5a4
            ULONG RespectIoPriority : 1;                                      //0x5a4
            ULONG ActivePageLists : 1;                                        //0x5a4
            ULONG SecureContext : 1;                                          //0x5a4
            ULONG ZeroPageThread : 1;                                         //0x5a4
            ULONG WorkloadClass : 1;                                          //0x5a4
            ULONG GenerateDumpOnBadHandleAccess : 1;                          //0x5a4
            ULONG BalanceSetManager : 1;                                      //0x5a4
            ULONG ReservedSameThreadPassiveFlags : 18;                        //0x5a4
        };
    };
    union
    {
        ULONG SameThreadApcFlags;                                           //0x5a8
        struct
        {
            UCHAR OwnsProcessAddressSpaceExclusive : 1;                       //0x5a8
            UCHAR OwnsProcessAddressSpaceShared : 1;                          //0x5a8
            UCHAR HardFaultBehavior : 1;                                      //0x5a8
            volatile UCHAR StartAddressInvalid : 1;                           //0x5a8
            UCHAR EtwCalloutActive : 1;                                       //0x5a8
            UCHAR SuppressSymbolLoad : 1;                                     //0x5a8
            UCHAR Prefetching : 1;                                            //0x5a8
            UCHAR OwnsVadExclusive : 1;                                       //0x5a8
            UCHAR SystemPagePriorityActive : 1;                               //0x5a9
            UCHAR SystemPagePriority : 3;                                     //0x5a9
            UCHAR AllowUserWritesToExecutableMemory : 1;                      //0x5a9
            UCHAR AllowKernelWritesToExecutableMemory : 1;                    //0x5a9
            UCHAR OwnsVadShared : 1;                                          //0x5a9
            UCHAR PasidMsrValid : 1;                                          //0x5a9
            UCHAR SlabReplenishInProgress : 1;                                //0x5aa
        };
    };
    UCHAR CacheManagerActive;                                               //0x5ac
    UCHAR DisablePageFaultClustering;                                       //0x5ad
    UCHAR ActiveFaultCount;                                                 //0x5ae
    UCHAR LockOrderState;                                                   //0x5af
    ULONG SharedPsModuleLockAcquires;                                       //0x5b0
    ULONG MmReserved;                                                       //0x5b4
    ULONGLONG AlpcMessageId;                                                //0x5b8
    union
    {
        VOID* AlpcMessage;                                                  //0x5c0
        ULONG AlpcReceiveAttributeSet;                                      //0x5c0
    };
    struct _LIST_ENTRY AlpcWaitListEntry;                                   //0x5c8
    LONG ExitStatus;                                                        //0x5d8
    ULONG CacheManagerCount;                                                //0x5dc
    ULONG IoBoostCount;                                                     //0x5e0
    ULONG IoQoSBoostCount;                                                  //0x5e4
    ULONG IoQoSThrottleCount;                                               //0x5e8
    ULONG KernelStackReference;                                             //0x5ec
    struct _LIST_ENTRY BoostList;                                           //0x5f0
    struct _LIST_ENTRY DeboostList;                                         //0x600
    ULONGLONG BoostListLock;                                                //0x610
    ULONGLONG IrpListLock;                                                  //0x618
    VOID* ReservedForSynchTracking;                                         //0x620
    struct _SINGLE_LIST_ENTRY CmCallbackListHead;                           //0x628
    struct _GUID* ActivityId;                                               //0x630
    struct _SINGLE_LIST_ENTRY SeLearningModeListHead;                       //0x638
    VOID* VerifierContext;                                                  //0x640
    VOID* AdjustedClientToken;                                              //0x648
    VOID* WorkOnBehalfThread;                                               //0x650
    struct _PS_PROPERTY_SET PropertySet;                                    //0x658
    VOID* PicoContext;                                                      //0x670
    ULONGLONG UserFsBase;                                                   //0x678
    ULONGLONG UserGsBase;                                                   //0x680
    struct _THREAD_ENERGY_VALUES* EnergyValues;                             //0x688
    union
    {
        ULONGLONG SelectedCpuSets;                                          //0x690
        ULONGLONG* SelectedCpuSetsIndirect;                                 //0x690
    };
    struct _EJOB* Silo;                                                     //0x698
    struct _UNICODE_STRING* ThreadName;                                     //0x6a0
    struct _CONTEXT* SetContextState;                                       //0x6a8
    VOID* EtwSupport;                                                       //0x6b0
    struct _LIST_ENTRY OwnerEntryListHead;                                  //0x6b8
    ULONGLONG DisownedOwnerEntryListLock;                                   //0x6c8
    struct _LIST_ENTRY DisownedOwnerEntryListHead;                          //0x6d0
    VOID* SchedulerSharedDataObject;                                        //0x6e0
    VOID* CmThreadInfo;                                                     //0x6e8
    VOID* FlsData;                                                          //0x6f0
    ULONG LastExpectedRunTime;                                              //0x6f8
    ULONG LastSoftParkElectionRunTime;                                      //0x6fc
    ULONGLONG LastSoftParkElectionGeneration;                               //0x700
    struct _GROUP_AFFINITY LastSoftParkElectionGroupAffinity;               //0x708
    ULONGLONG UserIsolationDomain;                                          //0x718
    union
    {
        struct _KAPC UpdateTebApc;                                          //0x720
        struct
        {
            UCHAR UpdateTebApcFill1[3];                                     //0x720
            CHAR Win32kPriorityFloor;                                       //0x723
        };
        struct
        {
            UCHAR UpdateTebApcFill2[4];                                     //0x720
            UCHAR LastSoftParkElectionQos;                                  //0x724
            UCHAR LastSoftParkElectionWorkloadType;                         //0x725
            UCHAR LastSoftParkElectionRunningType;                          //0x726
            UCHAR MmSlabIdentity;                                           //0x727
        };
        struct
        {
            UCHAR UpdateTebApcFill3[64];                                    //0x720
            union _RTL_THREAD_RNG_STATE RngState;                           //0x760
        };
        struct
        {
            UCHAR UpdateTebApcFill4[72];                                    //0x720
            VOID* UsedByRngState;                                           //0x768
        };
        struct
        {
            UCHAR UpdateTebApcFill5[83];                                    //0x720
            UCHAR UpdateTebSpareByte2;                                      //0x773
            ULONG HeapData;                                                 //0x774
        };
    };
    ULONGLONG Win32kThreadLock;                                             //0x778
    VOID* ThreadIndex;                                                      //0x780
    VOID* MmFaultClusterContext;                                            //0x788
    struct _EX_FAST_REF ProcessFastRef;                                     //0x790
};