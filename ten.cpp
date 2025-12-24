#include <iostream>
#include <windows.h>
#include <conio.h>

using namespace std;

HANDLE threads[4];           
volatile bool running = true;
int iter[4] = { 0 };     

 int id1 = 0;
    int id2 = 1;
    int id3 = 2;
    int id4 = 3;


DWORD WINAPI thread1(LPVOID param) {
  
    while (running) {
        int x = 0;
        for (int i = 0; i < 1000; i++) {
            x = x + 1;
        }
        iter[id1]++;
    }
    return 0;
}


DWORD WINAPI thread2(LPVOID param) {
   
    while (running) {
        int y = 1;
        for (int i = 1; i < 1000; i++) {
            y = y *400;
        }
        iter[id2]++;
    }
    return 0;
}
DWORD WINAPI thread3(LPVOID param) {
   
    while (running) {
        int z = 0;
        for (int i = 0; i < 800; i++) {
            z = z + i+6789;
        }
        iter[id3]++;
    }
    return 0;
}

DWORD WINAPI angry(LPVOID param) {
   
    while (running) {
        double shiza = 1.0;
        for (int i = 0; i < 100; i++) {
            shiza = shiza * 100;
        }
        iter[id4]++;
    }
    return 0;
}


void showStats() {
    system("cls");
    cout << "Вы можете" << endl;
    cout << "1-3: поменять приоритет потока" << endl;
    cout << "4: запустить загрузчик" << endl;
    cout << "5: выйти" << endl;
    cout << "________________" << endl << endl;

    for (int i = 0; i < 3; i++) {
        int priority = GetThreadPriority(threads[i]);
        cout << "Поток " << (i + 1) << ": " << iter[i] << " итерации . приоритет: " << priority << endl;
    }
    if (threads[3] != NULL) {
        int priority = GetThreadPriority(threads[3]);
        cout << "Поток " << 4 << ": " << iter[3] << " итерации . приоритет: " << priority << endl;
    }
    cout << endl;
}

// Изменить приоритет
void changePriority(int threadNum) {
    cout << "Выберите какой вы хотите поставить приоритет" << threadNum << " (1-7):" << endl;
    cout << "1: THREAD_PRIORITY_IDLE " << endl;
    cout << "2: THREAD_PRIORITY_LOWEST " << endl;
    cout << "3: THREAD_PRIORITY_BELOW_NORMAL " << endl;
    cout << "4: THREAD_PRIORITY_NORMAL" << endl;
    cout << "5: THREAD_PRIORITY_ABOVE_NORMAL " << endl;
    cout << "6:  THREAD_PRIORITY_HIGHEST " << endl;
    cout << "__________";

    int choice;
    cin >> choice;

    int newPriority;
    switch (choice) {
    case 1: newPriority = THREAD_PRIORITY_IDLE;
        break;
    case 2: newPriority = THREAD_PRIORITY_LOWEST;
        break;
    case 3: newPriority = THREAD_PRIORITY_BELOW_NORMAL;
        break;
    case 4: newPriority = THREAD_PRIORITY_NORMAL;
        break;
    case 5: newPriority = THREAD_PRIORITY_ABOVE_NORMAL;
        break;
    case 6: newPriority = THREAD_PRIORITY_HIGHEST;//высший но меньше чем высший снизу
        break;
    case 7: newPriority = THREAD_PRIORITY_TIME_CRITICAL;//высший
        break;
    default: newPriority = THREAD_PRIORITY_NORMAL;
        break;
    }

    SetThreadPriority(threads[threadNum - 1], newPriority);
   
}

int main() {
   
    setlocale(LC_ALL, "Russian");
  
    threads[0] = CreateThread(NULL, 0, thread1, NULL, 0, NULL);
    SetThreadPriority(threads[0], THREAD_PRIORITY_NORMAL);

    threads[1] = CreateThread(NULL, 0, thread2, NULL, 0, NULL);
    SetThreadPriority(threads[1], THREAD_PRIORITY_NORMAL);

    threads[2] = CreateThread(NULL, 0, thread3, NULL, 0, NULL);
    SetThreadPriority(threads[2], THREAD_PRIORITY_NORMAL);


    while (running) {
        showStats();

        if (_kbhit()) {
            char vib = _getch();
            if (vib == '1' || vib == '2' || vib == '3') {
                changePriority(vib - '0');
            }
            else if (vib == '4') {
               
                    threads[3] = CreateThread(NULL, 0, angry, NULL, 0, NULL);
                 
                    SetThreadPriority(threads[3], THREAD_PRIORITY_TIME_CRITICAL);//приоритет потока реального времени
                    showStats();
                    Sleep(2000);
         
                    SetThreadPriority(threads[3], THREAD_PRIORITY_NORMAL);
                
            }
            else if (vib == '5') { 
                running = false;//выход((
            }
        }

        Sleep(100);
    }

    running = false;

    WaitForMultipleObjects(3, threads, TRUE, 2000);
    
        WaitForSingleObject(threads[3], 2000);
   
    for (int i = 0; i < 4; i++) {
        if (threads[i] != NULL) {
            CloseHandle(threads[i]);
        }
    }

    cout << "The end" << endl;
    return 0;
}