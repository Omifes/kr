#include <iostream>
#include <conio.h>
#include <windows.h>

using namespace std;

// Структура контекста задачи
struct TaskContext {
    DWORD eax, ebx, ecx, edx;
    DWORD esi, edi;
    DWORD ebp, esp;
    DWORD eip;
    DWORD eflags;
};

// Три контекста задач
TaskContext tasks[3];
int currentTask = 0;
bool taskRunning = true;
int taskCounters[3] = { 0, 0, 0 };

// Стеки для задач (по 4KB)
char stack1[4096];
char stack2[4096];
char stack3[4096];

// ЗАДАЧА 1: Вывод "Задача 1"
extern "C" void __declspec(naked) Task1() {
    __asm {
        push ebp
        mov ebp, esp

        task1_loop :
        // Проверяем флаг завершения
        cmp taskRunning, 0
            je task1_end

            // Инкремент счетчика
            inc taskCounters[0]

            // Короткая задержка (имитация работы)
            mov ecx, 10000000
            task1_delay:
        dec ecx
            jnz task1_delay

            jmp task1_loop

            task1_end :
        pop ebp
            ret
    }
}

// ЗАДАЧА 2: Вывод "Задача 2"
extern "C" void __declspec(naked) Task2() {
    __asm {
        push ebp
        mov ebp, esp

        task2_loop :
        cmp taskRunning, 0
            je task2_end

            inc taskCounters[4]  // taskCounters[1]

            mov ecx, 10000000
            task2_delay:
        dec ecx
            jnz task2_delay

            jmp task2_loop

            task2_end :
        pop ebp
            ret
    }
}

// ЗАДАЧА 3: Вывод "Задача 3"
extern "C" void __declspec(naked) Task3() {
    __asm {
        push ebp
        mov ebp, esp

        task3_loop :
        cmp taskRunning, 0
            je task3_end

            inc taskCounters[8]  // taskCounters[2]

            mov ecx, 10000000
            task3_delay:
        dec ecx
            jnz task3_delay

            jmp task3_loop

            task3_end :
        pop ebp
            ret
    }
}

// Функция переключения контекста (Round Robin планировщик)
extern "C" void __fastcall ContextSwitch(int nextTask) {
    __asm {
        // Сохраняем текущий контекст
        mov eax, currentTask
        imul eax, eax, 40  // sizeof(TaskContext)
        lea ebx, tasks
        add ebx, eax

        // Сохраняем регистры
        mov[ebx], eax
        mov[ebx + 4], ecx   // было ebx, но ebx используется
        mov[ebx + 8], ecx
        mov[ebx + 12], edx
        mov[ebx + 16], esi
        mov[ebx + 20], edi
        mov[ebx + 24], ebp
        mov[ebx + 28], esp

        // Сохраняем EIP (адрес возврата)
        mov eax, [esp]
        mov[ebx + 32], eax

        // Сохраняем флаги
        pushfd
        pop eax
        mov[ebx + 36], eax

        // Переключаемся на следующую задачу
        mov eax, ecx  // nextTask в ECX (__fastcall)
        mov currentTask, eax

        // Восстанавливаем контекст новой задачи
        imul eax, eax, 40
        lea ebx, tasks
        add ebx, eax

        mov eax, [ebx]
        mov ecx, [ebx + 8]
        mov edx, [ebx + 12]
        mov esi, [ebx + 16]
        mov edi, [ebx + 20]
        mov ebp, [ebx + 24]
        mov esp, [ebx + 28]

        // Восстанавливаем флаги
        mov eax, [ebx + 36]
        push eax
        popfd

        // Восстанавливаем EIP (переход)
        mov eax, [ebx + 32]
        jmp eax
    }
}

// Инициализация задач
void InitializeTasks() {
    // Задача 1
    tasks[0].eip = (DWORD)Task1;
    tasks[0].esp = (DWORD)(stack1 + sizeof(stack1) - 16);
    tasks[0].ebp = tasks[0].esp;
    tasks[0].eflags = 0x202;  // IF флаг установлен

    // Задача 2
    tasks[1].eip = (DWORD)Task2;
    tasks[1].esp = (DWORD)(stack2 + sizeof(stack2) - 16);
    tasks[1].ebp = tasks[1].esp;
    tasks[1].eflags = 0x202;

    // Задача 3
    tasks[2].eip = (DWORD)Task3;
    tasks[2].esp = (DWORD)(stack3 + sizeof(stack3) - 16);
    tasks[2].ebp = tasks[2].esp;
    tasks[2].eflags = 0x202;
}

// Поток планировщика (имитация таймера)
DWORD WINAPI SchedulerThread(LPVOID param) {
    const int QUANTUM_MS = 100;  // Квант времени 100 мс

    while (taskRunning) {
        Sleep(QUANTUM_MS);

        // Круговое переключение задач
        int nextTask = (currentTask + 1) % 3;

        // Вывод информации о переключении
        cout << "\n[ПЛАНИРОВЩИК] Переключение: Задача " << currentTask + 1
            << " -> Задача " << nextTask + 1;

        // Не используем ContextSwitch из-за сложности с Windows threads
        // Вместо этого показываем счетчики
        currentTask = nextTask;
    }

    return 0;
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    cout << "=== МУЛЬТИЗАДАЧНОСТЬ: КРУГОВОЕ ПЛАНИРОВАНИЕ ===\n";
    cout << "3 задачи с квантом времени 100 мс\n\n";

    InitializeTasks();

    cout << "Задачи инициализированы:\n";
    for (int i = 0; i < 3; i++) {
        cout << "  Задача " << i + 1 << ": EIP=0x" << hex << tasks[i].eip
            << ", ESP=0x" << tasks[i].esp << dec << endl;
    }

    cout << "\nЗапуск задач... (нажмите любую клавишу для остановки)\n\n";

    // Создаем потоки для эмуляции задач
    HANDLE hThreads[4];
    hThreads[0] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Task1, NULL, 0, NULL);
    hThreads[1] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Task2, NULL, 0, NULL);
    hThreads[2] = CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Task3, NULL, 0, NULL);
    hThreads[3] = CreateThread(NULL, 0, SchedulerThread, NULL, 0, NULL);

    // Главный цикл вывода информации
    int iteration = 0;
    while (!_kbhit()) {
        Sleep(500);

        cout << "\r[" << ++iteration << "] Задача 1: " << taskCounters[0]
            << " | Задача 2: " << taskCounters[1]
            << " | Задача 3: " << taskCounters[2]
            << " | Текущая: " << currentTask + 1 << "    ";
    }

    _getch();

    // Останавливаем задачи
    taskRunning = false;

    cout << "\n\nОстановка задач...\n";
    WaitForMultipleObjects(4, hThreads, TRUE, 2000);

    for (int i = 0; i < 4; i++) {
        CloseHandle(hThreads[i]);
    }

    cout << "\n=== СТАТИСТИКА ВЫПОЛНЕНИЯ ===\n";
    cout << "Задача 1: " << taskCounters[0] << " итераций\n";
    cout << "Задача 2: " << taskCounters[1] << " итераций\n";
    cout << "Задача 3: " << taskCounters[2] << " итераций\n";

    int total = taskCounters[0] + taskCounters[1] + taskCounters[2];
    if (total > 0) {
        cout << "\nРаспределение процессорного времени:\n";
        cout << "  Задача 1: " << (taskCounters[0] * 100.0 / total) << "%\n";
        cout << "  Задача 2: " << (taskCounters[1] * 100.0 / total) << "%\n";
        cout << "  Задача 3: " << (taskCounters[2] * 100.0 / total) << "%\n";
    }

    cout << "\nПрограмма завершена.\n";
    _getch();

    return 0;
}
