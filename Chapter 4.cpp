// Библиотеки ядра Windows (ntifs.h обязательно ставим ВЫШЕ ntddk.h!)
#include <ntifs.h>
#include <ntddk.h>

// Коробочка для данных
struct KorobochkaDannih {
    ULONG NomerPotoka; // ID потока
    int Prioritet;     // Новый приоритет (от 1 до 31)
};

// Секретный шифр команды
#define SHIFR_SMENIT_PRIORITET CTL_CODE(0x8000, 0x800, METHOD_NEITHER, FILE_ANY_ACCESS)

NTSTATUS ObrabotchikKomand(PDEVICE_OBJECT Ustroistvo, PIRP Konvert) {
    UNREFERENCED_PARAMETER(Ustroistvo);

    // 1. Открываем конверт и достаём листок с деталями заказа
    auto listok = IoGetCurrentIrpStackLocation(Konvert);
    auto resultat = STATUS_SUCCESS;

    // 2. Смотрим на шифр команды, который прислала программа
    switch (listok->Parameters.DeviceIoControl.IoControlCode) {
    case SHIFR_SMENIT_PRIORITET: {
        // 3. Проверяем: размер коробочки не меньше нужного?
        if (listok->Parameters.DeviceIoControl.InputBufferLength < sizeof(KorobochkaDannih)) {
            resultat = STATUS_BUFFER_TOO_SMALL;
            break;
        }

        // 4. Достаём саму коробочку с данными
        auto dannie = (KorobochkaDannih*)listok->Parameters.DeviceIoControl.Type3InputBuffer;
        if (dannie == nullptr) {
            resultat = STATUS_INVALID_PARAMETER;
            break;
        }

        // 5. Проверяем, что приоритет адекватный (от 1 до 31)
        if (dannie->Prioritet < 1 || dannie->Prioritet > 31) {
            resultat = STATUS_INVALID_PARAMETER;
            break;
        }

        // 6. Ищем в ядре сам объект потока по его номеру
        PETHREAD Potok;
        resultat = PsLookupThreadByThreadId(ULongToHandle(dannie->NomerPotoka), &Potok);
        if (!NT_SUCCESS(resultat)) {
            break;
        }

        // 7. Меняем потоку приоритет и отпускаем объект
        KeSetPriorityThread((PKTHREAD)Potok, dannie->Prioritet);
        ObDereferenceObject(Potok);
        break;
    }

    default:
        // Если прислали неизвестный шифр — отказываем
        resultat = STATUS_INVALID_DEVICE_REQUEST;
        break;
    }

    // 8. Ставим печать на конверте и отправляем ответ обратно программе
    Konvert->IoStatus.Status = resultat;
    Konvert->IoStatus.Information = 0;
    IoCompleteRequest(Konvert, IO_NO_INCREMENT);
    return resultat;
}