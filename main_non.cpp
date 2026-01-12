#include "non.h"


int main() {
    using namespace std;
    initPuzzles();  // Инициализация начального набора
    
    cout << "    ДОБРО ПОЖАЛОВАТЬ!!" << endl;
    
    char ch;
    cout << "\nХотите увидеть правила игры? (y/n): ";
    cin >> ch;
    cin.ignore();
    
    if (ch == 'y' || ch== 'Y') {
        showRules();
    }

    int choice;
    
    do {
        cout << "\n    ГЛАВНОЕ МЕНЮ" << endl;
        cout << "1. Выбрать нонограмму для решения" << endl;
        cout << "2. Добавить нонограмму" << endl;
        cout << "3. Сохранить текущую нонограмму" << endl;
        cout << "0. Выход" << endl;
        cout << "Выберите действие: ";
        
        cin >> choice;
        cin.ignore();
        
        switch (choice) {
            case 1:
                selectPuzzle();  
                break;
            case 2:
                addFromImage();
                break;
            case 3:
                save();
                break;
            case 0:
                cout << "Выход..." << endl;
                break;
            default:
                cout << "Неверный выбор!" << endl;
        }
        
    } while (choice != 0);
    
    return 0;
}