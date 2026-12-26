#include <iostream>
#include <string>
#include <io.h>
#include <fcntl.h>

/*
* 
* 
* 
Введите предложение: Арбуз - это крупный многосемянный плод бахчевой культуры семейства Тыквенные (по ботанической классификации - тыквина, в быту его часто называют ягодой), который на 91-94 % состоит из воды и ценится за сочную сладкую мякоть.
Результат: Арбуз - Это Крупный Многосемянный Плод Бахчевой Культуры Семейства Тыквенные (По Ботанической Классификации - Тыквина, В Быту Его Часто Называют Ягодой), Который На 91-94 % Состоит Из Воды И Ценится За Сочную Сладкую Мякоть.
Введите слово: Арбуз
4) учет регистра: найдено
5) Без учета регистра: найдено


*/

// ну забыл я моментом как пишется getline что уж паделать 

bool arbyz(wchar_t c);
wchar_t low(wchar_t c);
wchar_t Up(wchar_t c);
bool findWord(std::wstring s, std::wstring w, bool ignoreCase = false);

int main()
{
    _setmode(_fileno(stdin), _O_U16TEXT);
    _setmode(_fileno(stdout), _O_U16TEXT);

    std::wstring text, word;
    std::wcout << L"Введите предложение: ";
    std::getline(std::wcin, text);

    if (text.empty())
    {
        std::wcout << L"Строка пуста!\n";
        return 0;
    }

    for (size_t i = 0; i < text.size(); ++i)
    {
        if (arbyz(text[i]))
        {
            text[i] = (i == 0 || !arbyz(text[i - 1])) ? Up(text[i]) : low(text[i]);
        }
    }
    if (text.back() != L'.') text += L'.';

    std::wcout << L"Результат: " << text << L"\nВведите слово: ";
    std::getline(std::wcin, word);

    std::wcout << L"4) учет регистра: " << (findWord(text, word) ? L"найдено\n" : L"не найдено\n");
    std::wcout << L"5) Без учета регистра: " << (findWord(text, word, true) ? L"найдено\n" : L"не найдено\n");

    return 0;
}

bool arbyz(wchar_t c)
{
    return (c >= L'A' && c <= L'Z') || (c >= L'a' && c <= L'z') || (c >= L'А' && c <= L'Я') || (c >= L'а' && c <= L'я') || c == L'Ё' || c == L'ё';
}

wchar_t low(wchar_t c)
{
    if ((c >= L'A' && c <= L'Z') || (c >= L'А' && c <= L'Я'))
    {
        return c + 32;
    }

    return c == L'Ё' ? L'ё' : c;
}

wchar_t Up(wchar_t c)
{
    if ((c >= L'a' && c <= L'z') || (c >= L'а' && c <= L'я'))
    {
        return c - 32;
    }

    return c == L'ё' ? L'Ё' : c;
}

bool findWord(std::wstring s, std::wstring w, bool ignoreCase)
{
    if (ignoreCase)
    {
        for (wchar_t& c : s) c = low(c);
        for (wchar_t& c : w) c = low(c);
    }
    std::wstring ar;
    for (size_t i = 0; i <= s.size(); ++i)
    {
        if (i < s.size() && arbyz(s[i]))
        {
            ar += s[i];
        }
        else if (!ar.empty())
        {
            if (ar == w) return true;
            ar.clear();
        }
    }
    return false;
}
