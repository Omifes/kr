#include <iostream>
#include <conio.h>
#include <windows.h>

using namespace std;

char result[256] = { 0 };

extern "C" void __fastcall NumberToWords(int number, char* buffer) {
    __asm {
        push ebx
        push esi
        push edi
        push ebp

        mov ebp, ecx
        mov esi, edx

        // Очищаем буфер
        mov edi, esi
        mov ecx, 256
        xor eax, eax
        rep stosb

        mov edi, esi
        mov eax, ebp

        // ===== 0 =====
        cmp eax, 0
        jne not_zero

        // "ноль"
        mov byte ptr[edi], 0xED    // н
        mov byte ptr[edi + 1], 0xEE  // о
        mov byte ptr[edi + 2], 0xEB  // л
        mov byte ptr[edi + 3], 0xFC  // ь
        add edi, 4
        jmp finish

        not_zero :
        // ===== СОТНИ =====
        cmp eax, 100
            jb no_hundreds

            cmp eax, 199
            jbe hundred_one

            cmp eax, 255
            ja no_hundreds

            // "двести "
            mov byte ptr[edi], 0xE4    // д
            mov byte ptr[edi + 1], 0xE2  // в
            mov byte ptr[edi + 2], 0xE5  // е
            mov byte ptr[edi + 3], 0xF1  // с
            mov byte ptr[edi + 4], 0xF2  // т
            mov byte ptr[edi + 5], 0xE8  // и
            mov byte ptr[edi + 6], ' '   // пробел
            add edi, 7
            sub eax, 200
            jmp process_tens

            hundred_one :
        // "сто "
        mov byte ptr[edi], 0xF1    // с
            mov byte ptr[edi + 1], 0xF2  // т
            mov byte ptr[edi + 2], 0xEE  // о
            mov byte ptr[edi + 3], ' '   // пробел
            add edi, 4
            sub eax, 100

            process_tens:
    no_hundreds:
        cmp eax, 0
            je finish
            cmp eax, 10
            jb ones_only
            cmp eax, 19
            ja tens_20plus

            // 10-19
            cmp eax, 10
            je ten
            cmp eax, 11
            je eleven
            cmp eax, 12
            je twelve
            cmp eax, 13
            je thirteen
            cmp eax, 14
            je fourteen
            cmp eax, 15
            je fifteen
            cmp eax, 16
            je sixteen
            cmp eax, 17
            je seventeen
            cmp eax, 18
            je eighteen
            jmp nineteen

            tens_20plus :
        cmp eax, 20
            jb ones_only
            cmp eax, 29
            jbe twenty
            cmp eax, 30
            jb ones_only
            cmp eax, 39
            jbe thirty
            cmp eax, 40
            jb ones_only
            cmp eax, 49
            jbe forty
            cmp eax, 50
            jb ones_only
            cmp eax, 59
            jbe fifty
            cmp eax, 60
            jb ones_only
            cmp eax, 69
            jbe sixty
            cmp eax, 70
            jb ones_only
            cmp eax, 79
            jbe seventy
            cmp eax, 80
            jb ones_only
            cmp eax, 89
            jbe eighty
            cmp eax, 90
            jb ones_only
            cmp eax, 99
            jbe ninety

            ones_only :
        cmp eax, 1
            je one
            cmp eax, 2
            je two
            cmp eax, 3
            je three
            cmp eax, 4
            je four
            cmp eax, 5
            je five
            cmp eax, 6
            je six
            cmp eax, 7
            je seven
            cmp eax, 8
            je eight
            cmp eax, 9
            je nine
            jmp finish

            // ===== ЧИСЛА С КОДАМИ =====

        one:
        // "один"
        mov byte ptr[edi], 0xEE    // о
            mov byte ptr[edi + 1], 0xE4  // д
            mov byte ptr[edi + 2], 0xE8  // и
            mov byte ptr[edi + 3], 0xED  // н
            add edi, 4
            jmp finish

            two :
        // "два"
        mov byte ptr[edi], 0xE4    // д
            mov byte ptr[edi + 1], 0xE2  // в
            mov byte ptr[edi + 2], 0xE0  // а
            add edi, 3
            jmp finish

            three :
        // "три"
        mov byte ptr[edi], 0xF2    // т
            mov byte ptr[edi + 1], 0xF0  // р
            mov byte ptr[edi + 2], 0xE8  // и
            add edi, 3
            jmp finish

            four :
        // "четыре"  ч = 0xF7
        mov byte ptr[edi], 0xF7    // ч
            mov byte ptr[edi + 1], 0xE5  // е
            mov byte ptr[edi + 2], 0xF2  // т
            mov byte ptr[edi + 3], 0xFB  // ы
            mov byte ptr[edi + 4], 0xF0  // р
            mov byte ptr[edi + 5], 0xE5  // е
            add edi, 6
            jmp finish

            five :
        // "пять"
        mov byte ptr[edi], 0xEF    // п
            mov byte ptr[edi + 1], 0xFF  // я
            mov byte ptr[edi + 2], 0xF2  // т
            mov byte ptr[edi + 3], 0xFC  // ь
            add edi, 4
            jmp finish

            six :
        // "шесть"
        mov byte ptr[edi], 0xF8    // ш
            mov byte ptr[edi + 1], 0xE5  // е
            mov byte ptr[edi + 2], 0xF1  // с
            mov byte ptr[edi + 3], 0xF2  // т
            mov byte ptr[edi + 4], 0xFC  // ь
            add edi, 5
            jmp finish

            seven :
        // "семь"
        mov byte ptr[edi], 0xF1    // с
            mov byte ptr[edi + 1], 0xE5  // е
            mov byte ptr[edi + 2], 0xEC  // м
            mov byte ptr[edi + 3], 0xFC  // ь
            add edi, 4
            jmp finish

            eight :
        // "восемь"
        mov byte ptr[edi], 0xE2    // в
            mov byte ptr[edi + 1], 0xEE  // о
            mov byte ptr[edi + 2], 0xF1  // с
            mov byte ptr[edi + 3], 0xE5  // е
            mov byte ptr[edi + 4], 0xEC  // м
            mov byte ptr[edi + 5], 0xFC  // ь
            add edi, 6
            jmp finish

            nine :
        // "девять"
        mov byte ptr[edi], 0xE4    // д
            mov byte ptr[edi + 1], 0xE5  // е
            mov byte ptr[edi + 2], 0xE2  // в
            mov byte ptr[edi + 3], 0xFF  // я
            mov byte ptr[edi + 4], 0xF2  // т
            mov byte ptr[edi + 5], 0xFC  // ь
            add edi, 6
            jmp finish

            ten :
        // "десять"
        mov byte ptr[edi], 0xE4    // д
            mov byte ptr[edi + 1], 0xE5  // е
            mov byte ptr[edi + 2], 0xF1  // с
            mov byte ptr[edi + 3], 0xFF  // я
            mov byte ptr[edi + 4], 0xF2  // т
            mov byte ptr[edi + 5], 0xFC  // ь
            add edi, 6
            jmp finish

            eleven :
        // "одиннадцать"  ц = 0xF6
        mov byte ptr[edi], 0xEE    // о
            mov byte ptr[edi + 1], 0xE4  // д
            mov byte ptr[edi + 2], 0xE8  // и
            mov byte ptr[edi + 3], 0xED  // н
            mov byte ptr[edi + 4], 0xED  // н
            mov byte ptr[edi + 5], 0xE0  // а
            mov byte ptr[edi + 6], 0xE4  // д
            mov byte ptr[edi + 7], 0xF6  // ц
            mov byte ptr[edi + 8], 0xE0  // а
            mov byte ptr[edi + 9], 0xF2  // т
            mov byte ptr[edi + 10], 0xFC // ь
            add edi, 11
            jmp finish

            twelve :
        // "двенадцать"
        mov byte ptr[edi], 0xE4    // д
            mov byte ptr[edi + 1], 0xE2  // в
            mov byte ptr[edi + 2], 0xE5  // е
            mov byte ptr[edi + 3], 0xED  // н
            mov byte ptr[edi + 4], 0xE0  // а
            mov byte ptr[edi + 5], 0xE4  // д
            mov byte ptr[edi + 6], 0xF6  // ц
            mov byte ptr[edi + 7], 0xE0  // а
            mov byte ptr[edi + 8], 0xF2  // т
            mov byte ptr[edi + 9], 0xFC  // ь
            add edi, 10
            jmp finish

            thirteen :
        // "тринадцать"
        mov byte ptr[edi], 0xF2    // т
            mov byte ptr[edi + 1], 0xF0  // р
            mov byte ptr[edi + 2], 0xE8  // и
            mov byte ptr[edi + 3], 0xED  // н
            mov byte ptr[edi + 4], 0xE0  // а
            mov byte ptr[edi + 5], 0xE4  // д
            mov byte ptr[edi + 6], 0xF6  // ц
            mov byte ptr[edi + 7], 0xE0  // а
            mov byte ptr[edi + 8], 0xF2  // т
            mov byte ptr[edi + 9], 0xFC  // ь
            add edi, 10
            jmp finish

            fourteen :
        // "четырнадцать"  ч = 0xF7, ц = 0xF6
        mov byte ptr[edi], 0xF7    // ч
            mov byte ptr[edi + 1], 0xE5  // е
            mov byte ptr[edi + 2], 0xF2  // т
            mov byte ptr[edi + 3], 0xFB  // ы
            mov byte ptr[edi + 4], 0xF0  // р
            mov byte ptr[edi + 5], 0xED  // н
            mov byte ptr[edi + 6], 0xE0  // а
            mov byte ptr[edi + 7], 0xE4  // д
            mov byte ptr[edi + 8], 0xF6  // ц
            mov byte ptr[edi + 9], 0xE0  // а
            mov byte ptr[edi + 10], 0xF2 // т
            mov byte ptr[edi + 11], 0xFC // ь
            add edi, 12
            jmp finish

            fifteen :
        // "пятнадцать"
        mov byte ptr[edi], 0xEF    // п
            mov byte ptr[edi + 1], 0xFF  // я
            mov byte ptr[edi + 2], 0xF2  // т
            mov byte ptr[edi + 3], 0xED  // н
            mov byte ptr[edi + 4], 0xE0  // а
            mov byte ptr[edi + 5], 0xE4  // д
            mov byte ptr[edi + 6], 0xF6  // ц
            mov byte ptr[edi + 7], 0xE0  // а
            mov byte ptr[edi + 8], 0xF2  // т
            mov byte ptr[edi + 9], 0xFC  // ь
            add edi, 10
            jmp finish

            sixteen :
        // "шестнадцать"
        mov byte ptr[edi], 0xF8    // ш
            mov byte ptr[edi + 1], 0xE5  // е
            mov byte ptr[edi + 2], 0xF1  // с
            mov byte ptr[edi + 3], 0xF2  // т
            mov byte ptr[edi + 4], 0xED  // н
            mov byte ptr[edi + 5], 0xE0  // а
            mov byte ptr[edi + 6], 0xE4  // д
            mov byte ptr[edi + 7], 0xF6  // ц
            mov byte ptr[edi + 8], 0xE0  // а
            mov byte ptr[edi + 9], 0xF2  // т
            mov byte ptr[edi + 10], 0xFC // ь
            add edi, 11
            jmp finish

            seventeen :
        // "семнадцать"
        mov byte ptr[edi], 0xF1    // с
            mov byte ptr[edi + 1], 0xE5  // е
            mov byte ptr[edi + 2], 0xEC  // м
            mov byte ptr[edi + 3], 0xED  // н
            mov byte ptr[edi + 4], 0xE0  // а
            mov byte ptr[edi + 5], 0xE4  // д
            mov byte ptr[edi + 6], 0xF6  // ц
            mov byte ptr[edi + 7], 0xE0  // а
            mov byte ptr[edi + 8], 0xF2  // т
            mov byte ptr[edi + 9], 0xFC  // ь
            add edi, 10
            jmp finish

            eighteen :
        // "восемнадцать"
        mov byte ptr[edi], 0xE2    // в
            mov byte ptr[edi + 1], 0xEE  // о
            mov byte ptr[edi + 2], 0xF1  // с
            mov byte ptr[edi + 3], 0xE5  // е
            mov byte ptr[edi + 4], 0xEC  // м
            mov byte ptr[edi + 5], 0xED  // н
            mov byte ptr[edi + 6], 0xE0  // а
            mov byte ptr[edi + 7], 0xE4  // д
            mov byte ptr[edi + 8], 0xF6  // ц
            mov byte ptr[edi + 9], 0xE0  // а
            mov byte ptr[edi + 10], 0xF2 // т
            mov byte ptr[edi + 11], 0xFC // ь
            add edi, 12
            jmp finish

            nineteen :
        // "девятнадцать"
        mov byte ptr[edi], 0xE4    // д
            mov byte ptr[edi + 1], 0xE5  // е
            mov byte ptr[edi + 2], 0xE2  // в
            mov byte ptr[edi + 3], 0xFF  // я
            mov byte ptr[edi + 4], 0xF2  // т
            mov byte ptr[edi + 5], 0xED  // н
            mov byte ptr[edi + 6], 0xE0  // а
            mov byte ptr[edi + 7], 0xE4  // д
            mov byte ptr[edi + 8], 0xF6  // ц
            mov byte ptr[edi + 9], 0xE0  // а
            mov byte ptr[edi + 10], 0xF2 // т
            mov byte ptr[edi + 11], 0xFC // ь
            add edi, 12
            jmp finish

            twenty :
        // "двадцать"
        mov byte ptr[edi], 0xE4    // д
            mov byte ptr[edi + 1], 0xE2  // в
            mov byte ptr[edi + 2], 0xE0  // а
            mov byte ptr[edi + 3], 0xE4  // д
            mov byte ptr[edi + 4], 0xF6  // ц
            mov byte ptr[edi + 5], 0xE0  // а
            mov byte ptr[edi + 6], 0xF2  // т
            mov byte ptr[edi + 7], 0xFC  // ь
            add edi, 8
            sub eax, 20
            jmp add_ones_if_needed

            thirty :
        // "тридцать"
        mov byte ptr[edi], 0xF2    // т
            mov byte ptr[edi + 1], 0xF0  // р
            mov byte ptr[edi + 2], 0xE8  // и
            mov byte ptr[edi + 3], 0xE4  // д
            mov byte ptr[edi + 4], 0xF6  // ц
            mov byte ptr[edi + 5], 0xE0  // а
            mov byte ptr[edi + 6], 0xF2  // т
            mov byte ptr[edi + 7], 0xFC  // ь
            add edi, 8
            sub eax, 30
            jmp add_ones_if_needed

            forty :
        // "сорок"
        mov byte ptr[edi], 0xF1    // с
            mov byte ptr[edi + 1], 0xEE  // о
            mov byte ptr[edi + 2], 0xF0  // р
            mov byte ptr[edi + 3], 0xEE  // о
            mov byte ptr[edi + 4], 0xEA  // к
            add edi, 5
            sub eax, 40
            jmp add_ones_if_needed

            fifty :
        // "пятьдесят"
        mov byte ptr[edi], 0xEF    // п
            mov byte ptr[edi + 1], 0xFF  // я
            mov byte ptr[edi + 2], 0xF2  // т
            mov byte ptr[edi + 3], 0xFC  // ь
            mov byte ptr[edi + 4], 0xE4  // д
            mov byte ptr[edi + 5], 0xE5  // е
            mov byte ptr[edi + 6], 0xF1  // с
            mov byte ptr[edi + 7], 0xFF  // я
            mov byte ptr[edi + 8], 0xF2  // т
            add edi, 9
            sub eax, 50
            jmp add_ones_if_needed

            sixty :
        // "шестьдесят"
        mov byte ptr[edi], 0xF8    // ш
            mov byte ptr[edi + 1], 0xE5  // е
            mov byte ptr[edi + 2], 0xF1  // с
            mov byte ptr[edi + 3], 0xF2  // т
            mov byte ptr[edi + 4], 0xFC  // ь
            mov byte ptr[edi + 5], 0xE4  // д
            mov byte ptr[edi + 6], 0xE5  // е
            mov byte ptr[edi + 7], 0xF1  // с
            mov byte ptr[edi + 8], 0xFF  // я
            mov byte ptr[edi + 9], 0xF2  // т
            add edi, 10
            sub eax, 60
            jmp add_ones_if_needed

            seventy :
        // "семьдесят"
        mov byte ptr[edi], 0xF1    // с
            mov byte ptr[edi + 1], 0xE5  // е
            mov byte ptr[edi + 2], 0xEC  // м
            mov byte ptr[edi + 3], 0xFC  // ь
            mov byte ptr[edi + 4], 0xE4  // д
            mov byte ptr[edi + 5], 0xE5  // е
            mov byte ptr[edi + 6], 0xF1  // с
            mov byte ptr[edi + 7], 0xFF  // я
            mov byte ptr[edi + 8], 0xF2  // т
            add edi, 9
            sub eax, 70
            jmp add_ones_if_needed

            eighty :
        // "восемьдесят"
        mov byte ptr[edi], 0xE2    // в
            mov byte ptr[edi + 1], 0xEE  // о
            mov byte ptr[edi + 2], 0xF1  // с
            mov byte ptr[edi + 3], 0xE5  // е
            mov byte ptr[edi + 4], 0xEC  // м
            mov byte ptr[edi + 5], 0xFC  // ь
            mov byte ptr[edi + 6], 0xE4  // д
            mov byte ptr[edi + 7], 0xE5  // е
            mov byte ptr[edi + 8], 0xF1  // с
            mov byte ptr[edi + 9], 0xFF  // я
            mov byte ptr[edi + 10], 0xF2 // т
            add edi, 11
            sub eax, 80
            jmp add_ones_if_needed

            ninety :
        // "девяносто"
        mov byte ptr[edi], 0xE4    // д
            mov byte ptr[edi + 1], 0xE5  // е
            mov byte ptr[edi + 2], 0xE2  // в
            mov byte ptr[edi + 3], 0xFF  // я
            mov byte ptr[edi + 4], 0xED  // н
            mov byte ptr[edi + 5], 0xEE  // о
            mov byte ptr[edi + 6], 0xF1  // с
            mov byte ptr[edi + 7], 0xF2  // т
            mov byte ptr[edi + 8], 0xEE  // о
            add edi, 9
            sub eax, 90

            add_ones_if_needed:
        cmp eax, 0
            je finish
            // Добавляем пробел
            mov byte ptr[edi], ' '
            inc edi
            // Добавляем единицы
            cmp eax, 1
            je one
            cmp eax, 2
            je two
            cmp eax, 3
            je three
            cmp eax, 4
            je four
            cmp eax, 5
            je five
            cmp eax, 6
            je six
            cmp eax, 7
            je seven
            cmp eax, 8
            je eight
            cmp eax, 9
            je nine

            finish :
        mov byte ptr[edi], 0

            pop ebp
            pop edi
            pop esi
            pop ebx
    }
}

int main() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    cout << "=== ПРЕОБРАЗОВАНИЕ ЧИСЕЛ В СЛОВА ===\n";
    cout << "Вариант 16: Вывод числа прописью (0-255)\n\n";

    // Тестовые числа
    int testNumbers[] = { 0, 1, 4, 11, 12, 13, 14, 15, 16, 17, 18, 19,
                         20, 21, 25, 30, 40, 55, 99, 100, 111, 128, 200, 255 };

    cout << "ТЕСТОВЫЕ ПРИМЕРЫ:\n";
    for (int i = 0; i < sizeof(testNumbers) / sizeof(testNumbers[0]); i++) {
        result[0] = '\0';
        NumberToWords(testNumbers[i], result);
        cout << testNumbers[i] << " = " << result << endl;
    }

    cout << "\n=== ВВОД ПОЛЬЗОВАТЕЛЯ ===\n";

    while (true) {
        int num;
        cout << "\nВведите число от 0 до 255 (или -1 для выхода): ";

        if (!(cin >> num)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Ошибка ввода!\n";
            continue;
        }

        if (num == -1) break;

        if (num < 0 || num > 255) {
            cout << "Число должно быть от 0 до 255!\n";
            continue;
        }

        result[0] = '\0';
        NumberToWords(num, result);
        cout << "Число " << num << " прописью: " << result << endl;
    }

    cout << "\nЗавершение программы...\n";
    _getch();

    return 0;
}
