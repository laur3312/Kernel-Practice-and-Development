#include <ntddk.h>

void TestIrql(void)
{
    KIRQL oldlevel1;
    KIRQL oldlevel2;
    KIRQL nowlevel;

    nowlevel = KeGetCurrentIrql();
    KdPrint(("Start: %u\n", nowlevel));

    KeRaiseIrql(APC_LEVEL, &oldlevel1);
    nowlevel = KeGetCurrentIrql();
    KdPrint(("At APC: %u\n", nowlevel));

    KeRaiseIrql(DISPATCH_LEVEL, &oldlevel2);
    nowlevel = KeGetCurrentIrql();
    KdPrint(("At Dispatch: %u\n", nowlevel));

    KeLowerIrql(oldlevel2);
    nowlevel = KeGetCurrentIrql();
    KdPrint(("Back to APC: %u\n", nowlevel));

    KeLowerIrql(oldlevel1);
    nowlevel = KeGetCurrentIrql();
    KdPrint(("Back to start: %u\n", nowlevel));
}
