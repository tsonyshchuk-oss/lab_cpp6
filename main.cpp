// Лабораторна робота №6. Реалізація алгоритмів обробки одновимірних масивів мовою C++
// Виконав: Онищук Тарас Сергійович, група 311
// Варіант: Array13 (завдання 1), Array91 (завдання 2)
//
// Консольні повідомлення англійською, щоб не залежати від кодування консолі Qt Creator.
// Нумерація елементів в умовах задач починається з 1 (A1, A2, ...),
// а індекси масиву в C++ - з 0, тому елемент з номером K має індекс K-1.

#include <iostream>   // cout, cin
#include <sstream>    // istringstream
#include <string>     // string, getline, to_string
#include <cstdlib>    // exit

using namespace std;

const int N = 50;       // максимальний розмір масиву
const int N_MIN = 2;    // мінімальний розмір масиву (за методичними вказівками)

// ====================== ОГОЛОШЕННЯ ФУНКЦІЙ (до main) ======================

// ---- допоміжні функції введення / виведення ----
string read_line();                                            // зчитує рядок з консолі
int input_int(const string& prompt, int pMin, int pMax);      // ціле число з діапазону [pMin; pMax]
double input_real(const string& prompt);                       // дійсне число
void input_array(double in_arr[N], int in_n);                  // введення in_n елементів масиву
void output_array(const string& title, const double out_arr[N], int out_n); // виведення масиву

// ---- Завдання 1, задача Array13 ----
int input_odd_size();                                          // введення непарного розміру N
void show_odd_desc(const double arr[N], int n);                // аналіз: A[N], A[N-2], ..., A[1]
void task_Array13();                                           // задача Array13 цілком

// ---- Завдання 2, задача Array91 ----
void delete_range(double arr[N], int& n, int k, int l);        // модифікація: видалити A[K]..A[L]
void task_Array91();                                           // задача Array91 цілком

// ---- Завдання 3 ----
void menu();                                                   // меню багаторазового вибору

// ================================ main ====================================

int main()
{
    menu();
    return 0;
}

// ====================== ВИЗНАЧЕННЯ ФУНКЦІЙ (після main) ===================

// Меню: багаторазовий вибір одного з двох завдань, поки користувач не введе 0
void menu()
{
    int choice;                         // номер пункту меню

    do
    {
        cout << endl << "=== Laboratory work 6 ===" << endl;
        cout << "1 - Array13 (odd-numbered elements in descending order)" << endl;
        cout << "2 - Array91 (delete elements from K to L)" << endl;
        cout << "0 - exit" << endl;
        cout << "Your choice: ";

        istringstream iss(read_line());
        if (!(iss >> choice))           // якщо ввели не число
            choice = -1;

        switch (choice)
        {
        case 1:
            task_Array13();
            break;
        case 2:
            task_Array91();
            break;
        case 0:
            cout << "Bye!" << endl;
            break;
        default:
            cout << "Wrong menu item! Enter 0, 1 or 2." << endl;
        }
    } while (choice != 0);              // повторюємо, доки не обрано вихід
}

// ------------------------ допоміжні функції --------------------------------

// Зчитує один рядок з консолі. Якщо потік введення закрито - завершує програму
string read_line()
{
    string line;
    if (!getline(cin, line))
    {
        cout << endl << "Input stream is closed." << endl;
        exit(0);
    }
    return line;
}

// Введення цілого числа з діапазону [pMin; pMax].
// Поки введено не ціле число, зайві символи ("12abc", "3.5") або число поза діапазоном -
// виводиться повідомлення про помилку і запит повторюється.
int input_int(const string& prompt, int pMin, int pMax)
{
    int value;
    while (true)
    {
        cout << prompt;
        istringstream iss(read_line());
        if (iss >> value)               // у рядку є ціле число
        {
            iss >> ws;                  // пропускаємо пробіли після числа
            if (iss.eof() && value >= pMin && value <= pMax)
                return value;           // дані коректні
        }
        cout << "Error! Enter an integer from " << pMin << " to " << pMax << "." << endl;
    }
}

// Введення дійсного числа; при помилці запит повторюється
double input_real(const string& prompt)
{
    double value;
    while (true)
    {
        cout << prompt;
        istringstream iss(read_line());
        if (iss >> value)               // у рядку є число
        {
            iss >> ws;
            if (iss.eof())              // і немає зайвих символів
                return value;
        }
        cout << "Error! Enter a real number (for example 2.5 or -7)." << endl;
    }
}

// Введення in_n елементів масиву (номери елементів - з 1)
void input_array(double in_arr[N], int in_n)
{
    for (int i = 0; i < in_n; i++)
        in_arr[i] = input_real("A" + to_string(i + 1) + " = ");
}

// Виведення масиву в рядок у порядку зростання індексів
void output_array(const string& title, const double out_arr[N], int out_n)
{
    cout << title << endl;
    if (out_n == 0)                     // після видалення масив може стати порожнім
        cout << "(array is empty)";
    for (int i = 0; i < out_n; i++)
        cout << out_arr[i] << " ";
    cout << endl;
}

// ---------------------------- Array13 --------------------------------------

// Введення розміру N для Array13: N - непарне число з діапазону [3; 49]
// (загальний діапазон розміру масиву 2..50, а непарні в ньому - 3, 5, ..., 49)
int input_odd_size()
{
    int n;
    while (true)
    {
        n = input_int("N (odd, 3..49) = ", N_MIN + 1, N - 1);
        if (n % 2 == 1)                 // перевірка непарності - тільки при введенні даних
            return n;
        cout << "Error! N must be an odd number." << endl;
    }
}

// Функція аналізу (Array13): виводить елементи з непарними номерами
// у порядку зменшення номерів: A[N], A[N-2], ..., A[1].
// Умовний оператор не використовується: оскільки N непарне, починаємо з номера N
// (індекс n-1) і крокуємо на 2 назад - так проходимо тільки непарні номери.
void show_odd_desc(const double arr[N], int n)
{
    cout << "Elements with odd numbers in descending order of numbers:" << endl;
    for (int i = n - 1; i >= 0; i -= 2) // i = n-1 відповідає номеру N, i = 0 - номеру 1
        cout << arr[i] << " ";
    cout << endl;
}

// Задача Array13 цілком: введення, виведення масиву, виведення результату
void task_Array13()
{
    double A[N];                        // масив
    int n;                              // фактичний розмір масиву

    cout << "Array13." << endl;
    n = input_odd_size();               // введення розміру
    input_array(A, n);                  // введення елементів
    output_array("Array A:", A, n);     // спершу весь масив
    show_odd_desc(A, n);                // потім результат
}

// ---------------------------- Array91 --------------------------------------

// Функція модифікації (Array91): видаляє з масиву елементи з номерами від k до l
// включно (1 <= k < l <= n). Допоміжний масив не використовується: елементи,
// що стоять після A[L], зсуваються вліво на cnt = l-k+1 позицій, розмір n зменшується.
void delete_range(double arr[N], int& n, int k, int l)
{
    int cnt = l - k + 1;                // кількість елементів, що видаляються
    for (int i = l; i < n; i++)         // індекс l - перший елемент після A[L]
        arr[i - cnt] = arr[i];          // зсув на cnt позицій вліво
    n = n - cnt;                        // новий розмір масиву
}

// Задача Array91 цілком: введення, виведення заданого масиву, видалення, виведення результату
void task_Array91()
{
    double A[N];                        // масив
    int n;                              // фактичний розмір масиву
    int K, L;                           // номери меж ділянки, що видаляється

    cout << "Array91." << endl;
    n = input_int("N (2..50) = ", N_MIN, N);
    input_array(A, n);
    K = input_int("K (1.." + to_string(n - 1) + ") = ", 1, n - 1);     // K < L <= N
    L = input_int("L (" + to_string(K + 1) + ".." + to_string(n) + ") = ", K + 1, n);

    output_array("Given array:", A, n); // спершу заданий масив
    delete_range(A, n, K, L);           // перетворення масиву
    cout << "Size of the resulting array: " << n << endl;
    output_array("Resulting array:", A, n); // потім змінений масив
}
