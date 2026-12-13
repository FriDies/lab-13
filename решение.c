#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>
#include <locale.h>
#include <string.h>
#include <ctype.h>

#define MAXSTR 200

int vverh(char* s);
int dopolni(char* s, int targetlen);
int add_spaces(char* s);
int find_two_upper(char* s);

int main()
{
	system("chcp 1251 > nul");
    int choice;
    char name[50];
    char greeting[MAXSTR];
    char str[MAXSTR];

    setlocale(LC_CTYPE, "RUS");

    do
    {
        printf("\n===== ЛАБОРАТОРНАЯ РАБОТА 13 (СТРОКИ) =====\n");
        printf("1 - Задание 1 (Приветствие, верхний регистр, длина 40)\n");
        printf("2 - Задание 2, п.9 (Пробел после каждой буквы имени)\n");
        printf("3 - Задание 3 / ДЗ (Вариант 21: Два слова с большой буквы)\n");
        printf("0 - Выход\n");
        printf("Выберите пункт: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            continue;
        }

        switch (choice)
        {
        case 1:
            printf("\nПожалуйста, введите ваше имя: ");
            scanf("%49s", name);

            strcpy(greeting, "Привет, ");
            strcat(greeting, name);
            printf("1.1: %s\n", greeting);

            vverh(name);
            strcpy(greeting, "Привет, ");
            strcat(greeting, name);
            printf("1.2: %s\n", greeting);

            dopolni(greeting, 40);
            printf("1.3: %s\n", greeting);
            break;

        case 2:
            printf("\nПожалуйста, введите ваше имя: ");
            scanf("%49s", name);

            add_spaces(name);
            strcpy(greeting, "Привет, ");
            strcat(greeting, name);
            strcat(greeting, "!");
            printf("Результат: %s\n", greeting);
            break;

        case 3:
            while (getchar() != '\n');
            printf("\nВведите строку (слова через пробел): ");
            fgets(str, MAXSTR, stdin);

            str[strcspn(str, "\n")] = 0;

            find_two_upper(str);
            break;

        case 0:
            printf("Завершение работы.\n");
            break;

        default:
            printf("Ошибка: неверный пункт меню.\n");
            break;
        }
    } while (choice != 0);
    return 0;
}

int vverh(char* s)
{
    while (*s != '\0')
    {
        *s = (char)toupper((unsigned char)*s);
        s++;
    }
    return 0;
}

int dopolni(char* s, int targetlen)
{
    int len = (int)strlen(s);
    while (len < targetlen && len < MAXSTR - 1)
    {
        s[len] = '!';
        len++;
    }
    s[len] = '\0';
    return 0;
}

int add_spaces(char* s)
{
    char temp[MAXSTR];
    int i = 0, j = 0;

    while (s[i] != '\0')
    {
        temp[j++] = s[i++];
        temp[j++] = ' ';
    }
    temp[j] = '\0';

    if (j > 0 && temp[j - 1] == ' ')
    {
        temp[j - 1] = '\0';
    }

    strcpy(s, temp);
    return 0;
}

int find_two_upper(char* s)
{
    char* words[100];
    int word_count = 0;
    char* p = s;

    while (*p != '\0')
    {
        while (*p == ' ' || *p == '\t') p++;
        if (*p == '\0') break;

        words[word_count++] = p;
        while (*p != '\0' && *p != ' ' && *p != '\t') p++;
        if (*p != '\0') *p++ = '\0';
    }

    int found = 0;
    for (int i = 0; i < word_count - 1; i++)
    {
        if (isupper((unsigned char)words[i][0]) && isupper((unsigned char)words[i + 1][0]))
        {
            printf("Найдены два соседних слова с большой буквы: '%s %s'\n", words[i], words[i + 1]);
            found = 1;
        }
    }

    if (!found)
    {
        printf("Не найдено двух соседних слов, начинающихся с большой буквы.\n");
    }

    return 0;
}