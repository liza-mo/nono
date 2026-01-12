#include "non.h"
#include <algorithm>
#include <sstream>


vector<Nonogram> puzzles;
Nonogram cur;
bool loaded = false;


void display() {
    using namespace std;
    if (!loaded) {
        cout << "Нонограмма не загружена!" << endl;
        return;
    }
    
    // Находим максимальное количество подсказок
    int maxRh = 0, maxCh = 0;
    for (int i = 0; i < cur.rh.size(); i++) {
        if (cur.rh[i].size() > maxRh) {
            maxRh = cur.rh[i].size();
        }
    }
    for (int i = 0; i < cur.ch.size(); i++) {
        if (cur.ch[i].size() > maxCh) {
            maxCh = cur.ch[i].size();
        }
    }
    
    
    for (int lvl = 0; lvl < maxCh; lvl++) {
        for (int i = 0; i < maxRh; i++) cout << "  ";
        for (int col = 0; col < cur.c; col++) {
            int idx = cur.ch[col].size() - maxCh + lvl;
            if (idx >= 0) cout << cur.ch[col][idx] << " ";
            else cout << "  ";
        }
        cout << endl;
    }
    
    
    for (int i = 0; i < maxRh; i++) cout << "  ";
    for (int col = 0; col < cur.c; col++) cout << "  ";
    cout << endl;
    
   
    for (int row = 0; row < cur.r; row++) {
        for (int idx = 0; idx < maxRh; idx++) {
            int ai = cur.rh[row].size() - maxRh + idx;
            if (ai >= 0) cout << cur.rh[row][ai] << " ";
            else cout << "  ";
        }
        for (int col = 0; col < cur.c; col++) {
            cout << cur.board[row][col] << " ";
        }
        cout << endl;
    }
}


bool check() {
    using namespace std;
    if (!loaded) {
        cout << "Нонограмма не загружена!" << endl;
        return false;
    }
    
    bool ok = true;
    
    // Проверка строк
    for (int i = 0; i < cur.r; i++) {
        vector<int> blocks;
        int cnt = 0;
        bool in_block = false;
        
        for (int j = 0; j < cur.c; j++) {
            if (cur.board[i][j] == '#') {
                cnt++;
                in_block = true;
            } else {
                if (in_block) {
                    blocks.push_back(cnt);
                    cnt = 0;
                    in_block = false;
                }
            }
        }
        
        if (in_block) {
            blocks.push_back(cnt);
        }
        
        // Сравниваем с подсказками
        if (blocks != cur.rh[i]) {
            ok = false;
            cout << "Ошибка в строке " << i+1 << "!" << endl;
            cout << "  Найдено: ";
            for (int b : blocks) cout << b << " ";
            cout << endl;
            cout << "  Ожидалось: ";
            for (int b : cur.rh[i]) cout << b << " ";
            cout << endl;
        }
    }
    
    
    for (int j = 0; j < cur.c; j++) {
        vector<int> blocks;
        int cnt = 0;
        bool in_block = false;
        
        for (int i = 0; i < cur.r; i++) {
            if (cur.board[i][j] == '#') {
                cnt++;
                in_block = true;
            } else {
                if (in_block) {
                    blocks.push_back(cnt);
                    cnt = 0;
                    in_block = false;
                }
            }
        }
        
        if (in_block) {
            blocks.push_back(cnt);
        }
        
       
        if (blocks != cur.ch[j]) {
            ok = false;
            cout << "Ошибка в столбце " << j+1 << "!" << endl;
            cout << "  Найдено: ";
            for (int b : blocks) cout << b << " ";
            cout << endl;
            cout << "  Ожидалось: ";
            for (int b : cur.ch[j]) cout << b << " ";
            cout << endl;
        }
    }
    
    if (ok) cout << "\nРешение верное!" << endl;
    else cout << "\nРешение содержит ошибки!" << endl;
    
    return ok;
}


void solveSimple() {
    using namespace std;
    if (!loaded) {
        cout << "Нонограмма не загружена!" << endl;
        return;
    }
    
    cout << "\nЗапуск решателя..." << endl;
    
    for (int row = 0; row < cur.r; row++) {
        const vector<int>& hints = cur.rh[row];
        int n = cur.c;
        
        
        if (hints.empty()) {
            for (int col = 0; col < n; col++) {
                cur.board[row][col] = '.';
            }
            continue;
        }
        
        
        int sum = 0;
        for (int i = 0; i < hints.size(); i++) {
            sum += hints[i];
        }
        int spaces = hints.size() - 1;
        
        // Если сумма блоков + пробелы = длине строки
        if (sum + spaces == n) {
            int col = 0;
            for (int i = 0; i < hints.size(); i++) { 
                for (int j = 0; j < hints[i]; j++) {
                    cur.board[row][col++] = '#';
                }
                if (i < hints.size() - 1) {
                    cur.board[row][col++] = '.';
                }
            }
            
        }
        
       
        for (int i = 0; i < hints.size(); i++) {
            int b = hints[i];
            if (b > n / 2) {
                int start = (n - b) / 2;
                for (int j = 0; j < b; j++) {
                    cur.board[row][start + j] = '#';
                }
                
            }
        }
    }
    
    cout << "Решатель завершил работу!" << endl;
    display();
}


void solveManual() {
    using namespace std;
    if (!loaded) {
        cout << "Нонограмма не загружена!" << endl;
        return;
    }
    
    cout << "\n    РУЧНОЕ РЕШЕНИЕ" << endl;
    cout << "Команды: # - закрасить, . - очистить, c - очистить доску, s - проверить, q - выход" << endl;
    
    display();
    
    while (true) {
        cout << "\nПодсказка! Чтобы был ввод команд c,s,q нужно ввести -1: "<<endl;
        
        
        int row, col;
        char ch;
        
        cout << "Введите номер строки: ";
        if (!(cin >> row)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Неверный формат! Используйте q, c, s или числа." << endl;
            continue;
        }
        
        if (row == -1) {
            cout << "Введите команду (q, c, s): ";
            char cmd;
            cin >> cmd;
            cin.ignore(1000, '\n');
            
            if (cmd == 'q') {
                cout << "Выход..." << endl;
                break;
            } else if (cmd == 'c') {
                for (int i = 0; i < cur.r; i++) {
                    for (int j = 0; j < cur.c; j++) {
                        cur.board[i][j] = '.';
                    }
                }
                cout << "Доска очищена!" << endl;
                display();
                continue;
            } else if (cmd == 's') {
                check();
                display();
                continue;
            } else {
                cout << "Неизвестная команда!" << endl;
                continue;
            }
        }
        
        cout << "Введите номер столбца: ";
        if (!(cin >> col)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Неверный формат!" << endl;
            continue;
        }
        
        cout << "Введите символ (#, ., x): ";
        if (!(cin >> ch)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Неверный формат!" << endl;
            continue;
        }
        
        cin.ignore(1000, '\n');
        
        if (row < 1 || row > cur.r || col < 1 || col > cur.c) {
            cout << "Неверные координаты! Диапазон: строки 1-" << cur.r 
                 << ", столбцы 1-" << cur.c << endl;
            continue;
        }

        if (ch == '#' || ch == '.' || ch == 'x') {
            cur.board[row-1][col-1] = ch;
            display();
        } else {
            cout << "Неверный символ! Допустимо: # (закрасить), . (очистить), x (пометить)" << endl;
        }
    }
}


void solveNonogram() {
    using namespace std;
    int choice;
    
    do {
        cout << "\n    РЕШЕНИЕ НОНОГРАММЫ" << endl;
        cout << "1. Ручное решение" << endl;
        cout << "2. Решатель (по строкам)" << endl;
        cout << "3. Проверить решение" << endl;
        cout << "4. Показать нонограмму" << endl;
        cout << "0. Вернуться в главное меню" << endl;
        cout << "Выберите действие: ";
        
        cin >> choice;
        cin.ignore();
        
        switch (choice) {
            case 1:
                solveManual();
                break;
            case 2:
                solveSimple();
                break;
            case 3:
                check();
                break;
            case 4:
                display();
                break;
            case 0:
                cout << "Возврат в главное меню..." << endl;
                break;
            default:
                cout << "Неверный выбор!" << endl;
        }
    } while (choice != 0);
}



void save() {
    using namespace std;
    if (!loaded) {
        cout << "Нонограмма не загружена!" << endl;
        return;
    }
    
    string fn;
    cout << "Введите имя файла: ";
    getline(cin, fn);
    
    ofstream file(fn);
    if (!file) {
        cout << "Ошибка создания файла!" << endl;
        return;
    }
    
    
    file << cur.r << " " << cur.c << endl;
    
    
    for (int i = 0; i < cur.r; i++) {
        for (int j = 0; j < cur.c; j++) {
            file << cur.board[i][j] << " ";
        }
        file << endl;
    }
    
    file.close();
    cout << "Нонограмма сохранена в файл: " << fn << endl;
}


void addFromImage() {
    using namespace std;
    Nonogram ng;
    
    cout << "\n    СОЗДАНИЕ НОНОГРАММЫ ПО ИЗОБРАЖЕНИЮ" << endl;
    cout << "Введите изображение нонограммы символами '#' и '.'" << endl;
    cout << "Пример строки: ..##..##.. (2 блока по 2)" << endl;
    cout << "               #####.... (1 блок из 5)" << endl;
    cout << "               ...#...#.. (2 блока по 1)" << endl;
    
    
    cout << "\nВведите количество строк: ";
    cin >> ng.r;
    cout << "Введите количество столбцов: ";
    cin >> ng.c;
    cin.ignore(); 
    
    if (ng.r <= 0 || ng.c <= 0 || ng.r > 20 || ng.c > 20) {
        cout << "Некорректные размеры! Максимум 20x20." << endl;
        return;
    }
    
    
    ng.board.resize(ng.r, vector<char>(ng.c, '.'));
    ng.sol.resize(ng.r, vector<char>(ng.c, '.'));
    ng.rh.resize(ng.r);
    ng.ch.resize(ng.c);
    
    
    cout << "\nВведите изображение (" << ng.r << " строк по " << ng.c << " символов):" << endl;
    cout << "Используйте: '#' - закрашенная клетка, '.' - пустая, пробелы игнорируются" << endl;
    
    for (int i = 0; i < ng.r; i++) {
        while (true) {
            cout << "Строка " << (i + 1) << ": ";
            string line;
            getline(cin, line);
            
            // Удаляем пробелы из строки
            string clean_line;
            for (char ch : line) {
                if (ch == '#' || ch == '.' || ch == 'x') {
                    clean_line += ch;
                } else if (ch != ' ') {
                    cout << "Предупреждение: символ '" << ch << "' проигнорирован" << endl;
                }
            }
            
            if (clean_line.length() != ng.c) {
                cout << "Неверная длина! Нужно " << ng.c << " символов, получено " 
                     << clean_line.length() << ". Попробуйте снова." << endl;
                continue;
            }
            
            // Сохраняем строку
            for (int j = 0; j < ng.c; j++) {
                ng.sol[i][j] = clean_line[j];
                ng.board[i][j] = '.';
            }
            break;
        }
    }
    
    cout << "\nВычисляю подсказки для строк..." << endl;
    for (int i = 0; i < ng.r; i++) {
        vector<int> blocks;
        int cnt = 0;
        bool in_block = false;
        
        for (int j = 0; j < ng.c; j++) {
            if (ng.sol[i][j] == '#') {
                cnt++;
                in_block = true;
            } else {
                if (in_block) {
                    blocks.push_back(cnt);
                    cnt = 0;
                    in_block = false;
                }
            }
        }
        
        if (in_block) {
            blocks.push_back(cnt);
        }
        
        ng.rh[i] = blocks;
        
        cout << "Строка " << (i + 1) << ": ";
        if (blocks.empty()) {
            cout << "0 (пустая)";
        } else {
            for (int k = 0; k < blocks.size(); k++) {
                cout << blocks[k];
                if (k < blocks.size() - 1) cout << ", ";
            }
        }
        cout << endl;
    }
    
    cout << "\nВычисляю подсказки для столбцов..." << endl;
    for (int j = 0; j < ng.c; j++) {
        vector<int> blocks;
        int cnt = 0;
        bool in_block = false;
        
        for (int i = 0; i < ng.r; i++) {
            if (ng.sol[i][j] == '#') {
                cnt++;
                in_block = true;
            } else {
                if (in_block) {
                    blocks.push_back(cnt);
                    cnt = 0;
                    in_block = false;
                }
            }
        }
        
        if (in_block) {
            blocks.push_back(cnt);
        }
        
        ng.ch[j] = blocks;
        
        cout << "Столбец " << (j + 1) << ": ";
        if (blocks.empty()) {
            cout << "0 (пустой)";
        } else {
            for (int k = 0; k < blocks.size(); k++) {
                cout << blocks[k];
                if (k < blocks.size() - 1) cout << ", ";
            }
        }
        cout << endl;
    }
    

    cout << "\nНонограмма создана успешно!" << endl;
    cout << "Размер: " << ng.r << "x" << ng.c << endl;
    cout << "\nПолученные подсказки:" << endl;
    
    // Отображаем нонограмму с подсказками
    cur = ng;
    loaded = true;
    display();
    
    cout << "\nСохранить эту нонограмму? (y/n): ";
    char choice;
    cin >> choice;
    cin.ignore();
    
    if (choice == 'y' || choice == 'Y') {
        puzzles.push_back(ng);
        cout << "Нонограмма добавлена в хранилище!" << endl;
    } else {
        loaded = false;
        cout << "Нонограмма не сохранена." << endl;
    }
}


void selectPuzzle() {
    using namespace std;
    if (puzzles.empty()) {
        cout << "Хранилище пусто! Добавьте нонограмму сначала." << endl;
        return;
    }
    
    cout << "\n    ВЫБОР НОНОГРАММЫ" << endl;
    for (int i = 0; i < puzzles.size(); i++) {
        cout << i+1 << ". Нонограмма " << puzzles[i].r << "x" << puzzles[i].c << endl;
    }
    
    cout << "Выберите номер (1-" << puzzles.size() << "): ";
    int choice;
    cin >> choice;
    cin.ignore();
    
    if (choice < 1 || choice > (int)puzzles.size()) {
        cout << "Неверный выбор!" << endl;
        return;
    }
    
    cur = puzzles[choice-1];
    loaded = true;
    cout << "Нонограмма загружена!" << endl;
    
    solveNonogram();
}

// Инициализация начального набора нонограмм
void initPuzzles() {
    Nonogram ng1;
    ng1.r = 5; ng1.c = 5;
    ng1.board = {{'.','.','.','.','.'},
                 {'.','.','.','.','.'},
                 {'.','.','.','.','.'},
                 {'.','.','.','.','.'},
                 {'.','.','.','.','.'}};
    ng1.rh = {{1}, {1}, {5}, {1}, {1}};
    ng1.ch = {{1}, {1}, {5}, {1}, {1}};
    ng1.sol = {{'.','.','#','.','.'},
               {'.','.','#','.','.'},
               {'#','#','#','#','#'},
               {'.','.','#','.','.'},
               {'.','.','#','.','.'}};
    puzzles.push_back(ng1);
    
    Nonogram ng2;
    ng2.r = 9; ng2.c = 9;
    ng2.board = vector<vector<char>>(9, vector<char>(9, '.'));
    ng2.rh = {{}, {3,3}, {9}, {9}, {9}, {7}, {5}, {3}, {1}};
    ng2.ch = {{3}, {5}, {6}, {7}, {7}, {7}, {6}, {5}, {3}};
    ng2.sol = {{'.','.','.','.','.','.','.','.','.'},
               {'.','#','#','#','.','#','#','#','.'},
               {'#','#','#','#','#','#','#','#','#'},
               {'#','#','#','#','#','#','#','#','#'},
               {'#','#','#','#','#','#','#','#','#'},
               {'.','#','#','#','#','#','#','#','.'},
               {'.','.','#','#','#','#','#','.','.'},
               {'.','.','.','#','#','#','.','.','.'},
               {'.','.','.','.','#','.','.','.','.'}};
    puzzles.push_back(ng2);
}


void showRules() {
    
    cout << "    ПРАВИЛА ИГРЫ - НОНОГРАММЫ\n";
    
    cout << "   ОСНОВНАЯ ИДЕЯ:\n";
    cout << "   Нонограмма — это логическая головоломка, где нужно\n";
    cout << "   восстановить скрытое изображение по числовым подсказкам.\n\n";
    
    cout << "   КАК ВЫГЛЯДИТ ПОЛЕ:\n";
    cout << "     Пример:\n";
    cout << "         1 2 1      ← подсказки для столбцов\n";
    cout << "         1 1 1\n";
    cout << "        -------\n";
    cout << "      1 1| . . .    ← подсказки строк и поле\n";
    cout << "      2 2| . . .\n";
    cout << "      1 1| . . .\n\n";
    
    cout << "   ЧТО ОЗНАЧАЮТ ЧИСЛА:\n";
    cout << "   Числа показывают, сколько подряд идущих закрашенных\n";
    cout << "   клеток должно быть в строке/столбце.\n";
    
    cout << "   ОСНОВНЫЕ ПРАВИЛА:\n";
    cout << "   1. Блоки клеток должны идти ТОЧНО в указанном порядке\n";
    cout << "   2. Между блоками ДОЛЖЕН быть минимум 1 пробел\n";
    cout << "   3. Нельзя менять порядок блоков\n";
    cout << "   4. Нельзя делать пробелы внутри блока\n\n";
    
    cout << "Нажмите Enter, чтобы вернуться в меню...";
    cin.ignore();
    cin.get();
}
