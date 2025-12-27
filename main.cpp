#include <iostream>
#include <cstdlib>
#include <iomanip> //setw
#include <windows.h> //для sleep
using namespace std;
//700 на "4"

void bubbleSort(int *arr, int *pfinish){
    for(int *ptr = arr; ptr<pfinish; ptr++){
        if(*(ptr+1) < *ptr){
            swap(*(ptr+1), *ptr);
        }
    }
}

void outputMatrixBlocks(int *arr, int *pfinish, const int N, const int sizeElement){
    int count = 0;
    for(int *ptr = arr; ptr <= pfinish; ptr++){
        cout << setw(sizeElement) << *ptr;
        count ++;
        if((ptr - arr + 1) % N == 0)
            cout << "\n";
        if(count%N == N/2)
            cout << "|";
        if(count == N*N/2){
            for(int i=0; i<N*sizeElement; i++)
                cout << "-";
            cout << "\n";
        }
    }
    cout << "\n";
}

void outputMatrix(int *arr, int *pfinish, const int N, const int sizeElement){
    int count = 0;
    for(int *ptr = arr; ptr <= pfinish; ptr++){
        cout << setw(sizeElement) << *ptr;
        count ++;
        if((ptr - arr + 1) % N == 0)
            cout << "\n";
    }
    cout << "\n";
}
void shakerSort(int *arr, int *pfinish){
    int *left = arr, *right = pfinish;
    bool swaped = true;
    while(swaped){
        swaped = false;
        for(int *ptr = left; ptr<right; ptr++){
            if(*(ptr+1) < *ptr){
                swap(*ptr, *(ptr+1));
                swaped = true;
            }
        }
        if (!swaped)
            break;
        swaped = false;
        right --;
        for(int *ptr = right; ptr > left; ptr--){
            if(*ptr < *(ptr-1)){
                swap(*ptr, *(ptr-1));
                swaped = true;
            }
        }
        left++;
    }
 }

int main()
{
    const int N = 6, sizeElement = 3, time = 70;
    int arr[N][N], leftBorder = 1, rightBorder = N*N, choice;
    int *pfinish = *arr + N*N -1;  //Наш компик видит, что в начале стоит указатель, поэтому сам умножает (N*N -1) на 4(то есть размер int)
    setlocale(0, "");
    COORD coord;
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    cout << "Выберите операцию:\n"
                "1 - заполнить матрицу спиралью\n"
                "2 - заполнить матрицу змейкой\n\n";
    cin >> choice;
    do{
        switch(choice){
            case 1:{
                system("cls");
                int bottom = N-1, top = 0, left = 0, right = N-1, *element = 0;
                while (top <= bottom && left <= right){
                    element = *(arr + top) + left;
                    for (int i = left; i <= right; i++){
                        *element = rand() % (rightBorder - leftBorder + 1) + leftBorder;
                        coord.X = i * sizeElement;
                        coord.Y = top;
                        SetConsoleCursorPosition(hConsole, coord);
                        cout << setw(sizeElement) << *element;
                        cout.flush();
                        Sleep(time);
                        element++;
                    }
                    top++;
                    element = *(arr + top) + right;
                    for (int i = top; i <= bottom; i++){
                        *element = rand() % (rightBorder - leftBorder + 1) + leftBorder;
                        coord.X = right*sizeElement;
                        coord.Y = i;
                        SetConsoleCursorPosition(hConsole, coord);
                        cout << setw(sizeElement) << *element;
                        cout.flush();
                        Sleep(time);
                        element += N;
                    }
                    right--;
                    element = *(arr + bottom) + right;
                    for (int i = right; i >= left; i--){
                        *element = rand() % (rightBorder - leftBorder + 1) + leftBorder;
                        coord.X = i*sizeElement;
                        coord.Y = bottom;
                        SetConsoleCursorPosition(hConsole, coord);
                        cout << setw(sizeElement) << *element;
                        cout.flush();
                        Sleep(time);
                        element--;
                    }
                    bottom--;
                    if (left <= right){
                        element = *(arr + bottom) + left;
                        for (int i = bottom; i >= top; i--) {
                            *element = rand() % (rightBorder - leftBorder + 1) + leftBorder;
                            coord.X = left*sizeElement;
                            coord.Y = i;
                            SetConsoleCursorPosition(hConsole, coord);
                            cout << setw(sizeElement) << *element;
                            cout.flush();
                            Sleep(time);
                            element -= N;
                        }
                        left++;
                    }
                }
                cout << endl;
                cout << "\n\n";
                coord.X = 0;
                coord.Y = N+1;
                SetConsoleCursorPosition(hConsole, coord);
                break;
            }
            case 2:{
                system("cls");
                int *element = 0;
                for(int column = 0; column < N; column++){
                    if(column % 2 == 0){             //вниз
                        element = *arr + column;
                        for(int i=0; i<N; i++){
                            *element = rand() % (rightBorder - leftBorder + 1) + leftBorder;
                            coord.X = column*sizeElement;
                            coord.Y = i;
                            SetConsoleCursorPosition(hConsole, coord);
                            cout << setw(sizeElement) << *element;
                            cout.flush();
                            Sleep(time);
                            element += N;
                        }
                    }
                    else{
                        element = *arr + N*(N-1) + column;
                        for(int i=N-1; i>=0; i--){
                            *element = rand() % (rightBorder - leftBorder + 1) + leftBorder;
                            coord.X = column*sizeElement;
                            coord.Y = i;
                            SetConsoleCursorPosition(hConsole, coord);
                            cout << setw(sizeElement) << *element;
                            cout.flush();
                            Sleep(time);
                            element -= N;
                        }                                //вверх

                    }
                }
                cout << endl;
                coord.X = 0;
                coord.Y = N+1;
                SetConsoleCursorPosition(hConsole, coord);
                break;
            }
            case 3:{
                cout << "Исходная матрица\n";
                outputMatrixBlocks(*arr, pfinish, N, sizeElement);
                for(int i=0; i<N/2; i++){
                    for(int j=0; j<N/2; j++){
                        int *leftTopElement = *(arr+i) + j;
                        int *rightTopElement = *(arr+i) + j + N/2;
                        swap(*leftTopElement, *rightTopElement);
                        int *leftBottomElement = *(arr+i+N/2) + j;
                        int *rightBottomElement = *(arr+i+N/2) + j + N/2;
                        swap(*leftBottomElement, *rightBottomElement);
                        swap(*leftTopElement, *rightBottomElement);
                    }
                }
                cout << "Матрица после перестановки\n";
                outputMatrixBlocks(*arr, pfinish, N, sizeElement);
                break;
            }
            case 4:{
                cout << "Исходная матрица\n";
                outputMatrixBlocks(*arr, pfinish, N, sizeElement);
                for(int i=0; i<N/2; i++){
                    for(int j=0; j<N/2; j++){
                        int *leftBottomElement = *(arr+i+N/2) + j;
                        int *rightTopElement = *(arr+i) + j + N/2;
                        swap(*leftBottomElement, *rightTopElement);
                        int *leftTopElement = *(arr+i) + j;
                        int *rightBottomElement = *(arr+i+N/2) + j + N/2;
                        swap(*leftTopElement, *rightBottomElement);
                    }
                }
                cout << "Матрица после перестановки\n";
                outputMatrixBlocks(*arr, pfinish, N, sizeElement);
                break;
            }
            case 5:{
                cout << "Исходная матрица\n";
                outputMatrixBlocks(*arr, pfinish, N, sizeElement);
                for(int i=0; i<(N/2); i++){
                    for(int j=0; j<N; j++){
                        int *topElement = *(arr+i) + j;
                        int *bottomElement = *(arr+i+(N/2)) + j;
                        swap(*topElement, *bottomElement);
                    }
                }
                cout << "Матрица после перестановки\n";
                outputMatrixBlocks(*arr, pfinish, N, sizeElement);
                break;
            }
            case 6:{
                cout << "Исходная матрица\n";
                outputMatrixBlocks(*arr, pfinish, N, sizeElement);
                for(int i=0; i<N; i++){
                    for(int j=0; j<N/2; j++){
                        int *leftElement = *(arr+i) + j;
                        int *rightElement = *(arr+i) + j+N/2;
                        swap(*leftElement, *rightElement);
                    }
                }
                cout << "Матрица после перестановки\n";
                outputMatrixBlocks(*arr, pfinish, N, sizeElement);
                break;
            }
            case 7:{
                shakerSort(*arr, pfinish);
                cout << "Отсортированная матрица\n";
                outputMatrix(*arr, pfinish, N, sizeElement);
                break;
            }
            case 8:{
                double number;
                cout << "Введите число\n";
                cin >> number;
                for(int *ptr = *arr; ptr<=pfinish; ptr++){
                    *ptr = *ptr - number;
                }
                cout << "Получившаяся матрица\n";
                outputMatrix(*arr, pfinish, N, sizeElement);
                break;
            }
            case 9:{
                double number;
                cout << "Введите число\n";
                cin >> number;
                for(int *ptr = *arr; ptr<=pfinish; ptr++){
                    *ptr = *ptr + number;
                }
                cout << "Получившаяся матрица\n";
                outputMatrix(*arr, pfinish, N, sizeElement);
                break;
            }
            case 10:{
                double number;
                cout << "Введите число\n";
                cin >> number;
                for(int *ptr = *arr; ptr<=pfinish; ptr++){
                    *ptr = *ptr * number;
                }
                cout << "Получившаяся матрица\n";
                outputMatrix(*arr, pfinish, N, sizeElement);
                break;
            }
            case 11:{
                double number;
                cout << "Введите число\n";
                cin >> number;
                for(int *ptr = *arr; ptr<=pfinish; ptr++){
                    *ptr = *ptr / number;
                }
                cout << "Получившаяся матрица\n";
                outputMatrix(*arr, pfinish, N, sizeElement);
                break;
            }
            case 12:{
                system("cls");
                int *element = 0;
                for(int column = N; column >= 0; column--){
                    if(column % 2 != 0){             //вниз
                        element = *arr + column;
                        for(int i=0; i<N; i++){
                            *element = rand() % (rightBorder - leftBorder + 1) + leftBorder;
                            coord.X = column*sizeElement;
                            coord.Y = i;
                            SetConsoleCursorPosition(hConsole, coord);
                            cout << setw(sizeElement) << *element;
                            cout.flush();
                            Sleep(time);
                            element += N;
                        }
                    }
                    else{
                        element = *arr + N*(N-1) + column;
                        for(int i=N-1; i>=0; i--){
                            *element = rand() % (rightBorder - leftBorder + 1) + leftBorder;
                            coord.X = column*sizeElement;
                            coord.Y = i;
                            SetConsoleCursorPosition(hConsole, coord);
                            cout << setw(sizeElement) << *element;
                            cout.flush();
                            Sleep(time);
                            element -= N;
                        }                                //вверх

                    }
                }
                cout << endl;
                coord.X = 0;
                coord.Y = N+1;
                SetConsoleCursorPosition(hConsole, coord);
                break;
            }
            default:
                cout << "Введено неверное значение\n";
        }
        cout << "Выберите операцию:\n"
                "0 - конец\n"
                "1 - заполнить матрицу спиралью\n"
                "2 - заполнить матрицу змейкой\n"
                "3 - переставить блоки способом a (по кругу)\n"
                "4 - переставить блоки способом b (наискосок)\n"
                "5 - переставить блоки способом c (поменять верх и низ)\n"
                "6 - переставить блоки способом d (поменять лево и право)\n"
                "7 - отсортировать ShakerSort\n"
                "8 - уменьшить каждый элемент на выбранное число\n"
                "9 - увеличить каждый элемент на выбранное число\n"
                "10 - умножить каждый элемент на выбранное число\n"
                "11 - разделить каждый элемент на выбранное число\n"
                "12 - змейка наоборот\n\n";
        cin >> choice;
    }
    while(choice);
    return 0;
}

/* перенос курсора по-другому
cout << "\x1b[" << (top + 1) << ";" << (i * 4 + 1) << "H";
        cout << setw(4) << *element;
        cout.flush();
*/

/*цикл для массива с использованием указателей
    pend = *arr + N*N -1; //Наш компик видит, что в начале стоит указатель, поэтому сам умножает (N*N -1) на 4(то есть размер int)
    for(int *ptr = *arr; ptr <=pend; ptr++){
        cout << *ptr << "\t";
        if((ptr - *arr + 1) % N == 0){
            cout << "\n";
        }
    }
    */
