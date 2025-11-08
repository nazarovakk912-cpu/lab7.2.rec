#include <iostream>
#include <iomanip>
#include <ctime>
#include <cstdlib>

using namespace std;

void CreateRow(int** a, const int rowNo, const int N, const int Low,
    const int High, int colNo)
{
    a[rowNo][colNo] = Low + rand() % (High - Low + 1);
    if (colNo < N - 1)
        CreateRow(a, rowNo, N, Low, High, colNo + 1);
}

void CreateRows(int** a, const int N, const int Low, const int High, int rowNo)
{
    CreateRow(a, rowNo, N, Low, High, 0);
    if (rowNo < N - 1)
        CreateRows(a, N, Low, High, rowNo + 1);
}

void PrintRow(int** a, const int rowNo, const int N, int colNo)
{
    cout << setw(6) << a[rowNo][colNo];
    if (colNo < N - 1)
        PrintRow(a, rowNo, N, colNo + 1);
    else
        cout << endl;
}

void PrintRows(int** a, const int N, int rowNo)
{
    PrintRow(a, rowNo, N, 0);
    if (rowNo < N - 1)
        PrintRows(a, N, rowNo + 1);
    else
        cout << endl;
}

void SearchMinIndexInRow(int** a, const int rowNo, const int N, int colNo, int& minCol)
{
    if (a[rowNo][colNo] < a[rowNo][minCol])
        minCol = colNo;
    if (colNo < N - 1)
        SearchMinIndexInRow(a, rowNo, N, colNo + 1, minCol);
}

void MoveRowMinsToSecondaryRec(int** a, const int N, int rowNo, bool& changed)
{
    int minCol = 0;
    if (N > 1)
        SearchMinIndexInRow(a, rowNo, N, 1, minCol);

    int targetCol = N - 1 - rowNo;

    if (minCol != targetCol) {
        int tmp = a[rowNo][minCol];
        a[rowNo][minCol] = a[rowNo][targetCol];
        a[rowNo][targetCol] = tmp;
        changed = true;
    }

    if (rowNo < N - 1)
        MoveRowMinsToSecondaryRec(a, N, rowNo + 1, changed);
}

int main()
{
    srand(static_cast<unsigned>(time(NULL)));

    int N;
    cout << "N = ";
    cin >> N;
    if (N <= 0) {
        cout << "Некоректний розмір N. Припинення роботи." << endl;
        return 1;
    }

    const int Low = -9;
    const int High = 9;

    int** a = new int* [N];
    for (int i = 0; i < N; ++i)
        a[i] = new int[N];

    CreateRows(a, N, Low, High, 0);
    cout << "\nПочаткова матриця:\n";
    PrintRows(a, N, 0);

    bool changed = false;
    MoveRowMinsToSecondaryRec(a, N, 0, changed);

    if (changed) {
        cout << "Матриця була змінена. Модифікована матриця:\n";
        PrintRows(a, N, 0);
    }
    else {
        cout << "Матриця не була змінена (у кожному рядку мінімум вже знаходився на побічній діагоналі).\n";
    }

    for (int i = 0; i < N; ++i)
        delete[] a[i];
    delete[] a;

    return 0;
}
