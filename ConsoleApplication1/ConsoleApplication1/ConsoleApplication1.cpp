#include <iostream>
#include <string>
#include <fstream>
#include <limits>
#include <sstream>
#include <cctype>
#include <algorithm>

using namespace std;

struct Pipe {
    string name;
    double length;
    int diameter;
    bool under_repair;
    bool created = false; // флаг - труба создана
};

struct CS {
    string name;
    int workshop_count;
    int working_workshop_count;
    string station_class;
    bool created = false; // флаг - КС создана
};

// удаление лишних пробелов
string trim(const string& str) {
    size_t start = str.find_first_not_of(" \t\n\r\f\v");
    if (start == string::npos) return "";

    size_t end = str.find_last_not_of(" \t\n\r\f\v");
    return str.substr(start, end - start + 1);
}

// содержит ли строка только буквы и цифры
bool isAlphanumeric(const string& str) {
    for (char c : str) {
        if (!isalnum(c) && c != ' ' && c != '-' && c != '_') {
            return false;
        }
    }
    return true;
}

// безопасное чтение целого числа
int getIntegerInput(const string& prompt, int min_val = 1, int max_val = numeric_limits<int>::max()) {
    int value;
    while (true) {
        cout << prompt;
        string input;
        getline(cin, input);
        input = trim(input);

        if (input.empty()) {
            cout << "Ошибка! Ввод не может быть пустым. Попробуйте снова.\n";
            continue;
        }

        // наличие нечисловых символов
        bool has_non_digit = false;
        for (size_t i = 0; i < input.size(); i++) {
            if (!isdigit(input[i])) {
                has_non_digit = true;
                break;
            }
        }

        if (has_non_digit) {
            cout << "Ошибка! Введите целое число. Попробуйте снова: ";
            continue;
        }

        stringstream ss(input);
        if (ss >> value) {
            if (value < min_val) {
                cout << "Ошибка! Значение должно быть не меньше " << min_val << ". Попробуйте снова: ";
            }
            else if (value > max_val) {
                cout << "Ошибка! Значение должно быть не больше " << max_val << ". Попробуйте снова: ";
            }
            else {
                return value;
            }
        }
        else {
            cout << "Ошибка! Введите корректное целое число. Попробуйте снова: ";
        }
    }
}

// безопасное чтение дробного числа
double getDoubleInput(const string& prompt, double min_val = 0.001, double max_val = 1e9) {
    double value;
    while (true) {
        cout << prompt;
        string input;
        getline(cin, input);
        input = trim(input);

        if (input.empty()) {
            cout << "Ошибка! Ввод не может быть пустым. Попробуйте снова.\n";
            continue;
        }

        // Пналичие нечисловых символов (кроме точки)
        bool has_invalid_char = false;
        bool has_dot = false;
        for (size_t i = 0; i < input.size(); i++) {
            if (input[i] == '.') {
                if (has_dot) {
                    has_invalid_char = true; // больше одной точки
                    break;
                }
                has_dot = true;
                continue;
            }
            if (!isdigit(input[i])) {
                has_invalid_char = true;
                break;
            }
        }

        if (has_invalid_char) {
            cout << "Ошибка! Введите число. Попробуйте снова: ";
            continue;
        }

        stringstream ss(input);
        if (ss >> value) {
            if (value < min_val) {
                cout << "Ошибка! Значение должно быть не меньше " << min_val << ". Попробуйте снова: ";
            }
            else if (value > max_val) {
                cout << "Ошибка! Значение должно быть не больше " << max_val << ". Попробуйте снова: ";
            }
            else {
                return value;
            }
        }
        else {
            cout << "Ошибка! Введите корректное число. Попробуйте снова: ";
        }
    }
}

// безопасное чтения строки
string getStringInput(const string& prompt, bool allow_empty = false, bool alphanumeric_only = false) {
    string value;
    while (true) {
        cout << prompt;
        getline(cin, value);
        value = trim(value);

        if (value.empty() && !allow_empty) {
            cout << "Ошибка! Ввод не может быть пустым. Попробуйте снова: ";
            continue;
        }

        if (alphanumeric_only && !value.empty() && !isAlphanumeric(value)) {
            cout << "Ошибка! Название может содержать только буквы, цифры, пробелы, дефисы и подчеркивания. Попробуйте снова: ";
            continue;
        }

        return value;
    }
}

// безопасное чтение да/нет
bool getYesNoInput(const string& prompt) {
    while (true) {
        string input = getStringInput(prompt, false, true);
        transform(input.begin(), input.end(), input.begin(), ::tolower);

        if (input == "да" || input == "д" || input == "yes" || input == "y" || input == "1" || input == "true") {
            return true;
        }
        else if (input == "нет" || input == "н" || input == "no" || input == "n" || input == "0" || input == "false") {
            return false;
        }
        else {
            cout << "Ошибка! Пожалуйста, введите 'да' или 'нет': ";
        }
    }
}

// функции для трубы
void createPipe(Pipe& p) {
    if (p.created) {
        cout << "Ошибка! Труба уже создана. Можно создать только одну трубу.\n";
        return;
    }

    cout << "\n=== Создание трубы ===\n";
    p.name = getStringInput("Введите название трубы: ", false, true);
    p.length = getDoubleInput("Введите длину трубы (км): ", 0.001, 10000);
    p.diameter = getIntegerInput("Введите диаметр трубы (мм): ", 10, 2000);
    p.under_repair = false;
    p.created = true;
    cout << "Труба '" << p.name << "' успешно создана!\n";
}

void editPipe(Pipe& p) {
    if (!p.created) {
        cout << "Ошибка! Сначала создайте трубу!\n";
        return;
    }

    cout << "\n=== Редактирование трубы '" << p.name << "' ===\n";
    cout << "Текущий статус: " << (p.under_repair ? "в ремонте" : "работает") << endl;
    cout << "Длина: " << p.length << " км (неизменяемый параметр)\n";
    cout << "Диаметр: " << p.diameter << " мм (неизменяемый параметр)\n";
    cout << "Название: " << p.name << " (неизменяемый параметр)\n\n";

    p.under_repair = getYesNoInput("Изменить статус ремонта? (да/нет): ");
    cout << "Статус ремонта изменен! Труба теперь "
        << (p.under_repair ? "в ремонте" : "работает") << endl;
}

void showPipe(const Pipe& p) {
    if (!p.created) {
        cout << "Труба не создана\n";
        return;
    }
    cout << "\n=== Информация о трубе ===\n"
        << "Название: " << p.name << "\n"
        << "Длина: " << p.length << " км\n"
        << "Диаметр: " << p.diameter << " мм\n"
        << "Статус: " << (p.under_repair ? "в ремонте" : "работает") << endl;
}

// функции для КС
void createCS(CS& cs) {
    if (cs.created) {
        cout << "Ошибка! КС уже создана. Можно создать только одну КС.\n";
        return;
    }

    cout << "\n=== Создание КС ===\n";
    cs.name = getStringInput("Введите название КС: ", false, true);
    cs.workshop_count = getIntegerInput("Введите количество цехов: ", 1, 100);

    // чтобы количество работающих цехов не превышало общее количество
    cs.working_workshop_count = getIntegerInput("Введите количество работающих цехов: ", 0, cs.workshop_count);

    cs.station_class = getStringInput("Введите класс станции: ", false, true);
    cs.created = true;
    cout << "КС '" << cs.name << "' успешно создана!\n";
}

void editCS(CS& cs) {
    if (!cs.created) {
        cout << "Ошибка! Сначала создайте КС!\n";
        return;
    }

    cout << "\n=== Редактирование КС '" << cs.name << "' ===\n";
    cout << "Название: " << cs.name << " (неизменяемый параметр)\n";
    cout << "Всего цехов: " << cs.workshop_count << " (неизменяемый параметр)\n";
    cout << "Класс станции: " << cs.station_class << " (неизменяемый параметр)\n";
    cout << "Текущее количество работающих цехов: " << cs.working_workshop_count << endl;

    cout << "\nВыберите действие:\n"
        << "1 - Запустить цех\n"
        << "2 - Остановить цех\n"
        << "0 - Отмена\n";

    int choice = getIntegerInput("Ваш выбор: ", 0, 2);

    if (choice == 1) {
        if (cs.working_workshop_count < cs.workshop_count) {
            cs.working_workshop_count++;
            cout << "Цех запущен! Теперь работает " << cs.working_workshop_count << " из " << cs.workshop_count << " цехов.\n";
        }
        else {
            cout << "Ошибка! Все цехи уже работают.\n";
        }
    }
    else if (choice == 2) {
        if (cs.working_workshop_count > 0) {
            cs.working_workshop_count--;
            cout << "Цех остановлен! Теперь работает " << cs.working_workshop_count << " из " << cs.workshop_count << " цехов.\n";
        }
        else {
            cout << "Ошибка! Нет работающих цехов для остановки.\n";
        }
    }
    else {
        cout << "Редактирование отменено.\n";
    }
}

void showCS(const CS& cs) {
    if (!cs.created) {
        cout << "КС не создана\n";
        return;
    }
    cout << "\n=== Информация о КС ===\n"
        << "Название: " << cs.name << "\n"
        << "Количество цехов: " << cs.workshop_count << "\n"
        << "Работающих цехов: " << cs.working_workshop_count << "\n"
        << "Класс станции: " << cs.station_class << endl;
}

// работа с файлами
bool saveToFile(const Pipe& p, const CS& cs, const string& filename = "data.txt") {
    if (!p.created && !cs.created) {
        cout << "Нет данных для сохранения!\n";
        return false;
    }

    ofstream fout(filename);
    if (!fout.is_open()) {
        cout << "Ошибка открытия файла '" << filename << "' для записи!\n";
        return false;
    }

    try {
        if (p.created) {
            fout << "[pipe]\n";
            fout << "name=" << p.name << "\n";
            fout << "length=" << p.length << "\n";
            fout << "diameter=" << p.diameter << "\n";
            fout << "under_repair=" << (p.under_repair ? "1" : "0") << "\n";
            fout << "created=" << (p.created ? "1" : "0") << "\n\n";
        }

        if (cs.created) {
            fout << "[cs]\n";
            fout << "name=" << cs.name << "\n";
            fout << "workshop_count=" << cs.workshop_count << "\n";
            fout << "working_workshop_count=" << cs.working_workshop_count << "\n";
            fout << "station_class=" << cs.station_class << "\n";
            fout << "created=" << (cs.created ? "1" : "0") << "\n\n";
        }

        if (fout.fail()) {
            throw runtime_error("Ошибка записи в файл");
        }

        fout.close();
        cout << "Данные успешно сохранены в файл '" << filename << "'!\n";
        return true;
    }
    catch (const exception& e) {
        cout << "Ошибка при сохранении: " << e.what() << "\n";
        fout.close();
        return false;
    }
}

bool loadFromFile(Pipe& p, CS& cs, const string& filename = "data.txt") {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cout << "Файл '" << filename << "' не найден!\n";
        return false;
    }

    // Сохранение исходных данных на случай ошибки загрузки
    Pipe original_pipe = p;
    CS original_cs = cs;

    try {
        p = Pipe();
        cs = CS();

        string line, section;
        while (getline(fin, line)) {
            line = trim(line);
            if (line.empty()) continue;

            if (line[0] == '[' && line[line.size() - 1] == ']') {
                section = line.substr(1, line.size() - 2);
                continue;
            }

            size_t delimiter_pos = line.find('=');
            if (delimiter_pos == string::npos) continue;

            string key = trim(line.substr(0, delimiter_pos));
            string value = trim(line.substr(delimiter_pos + 1));

            if (section == "pipe") {
                if (key == "name") p.name = value;
                else if (key == "length") p.length = stod(value);
                else if (key == "diameter") p.diameter = stoi(value);
                else if (key == "under_repair") p.under_repair = (value == "1");
                else if (key == "created") p.created = (value == "1");
            }
            else if (section == "cs") {
                if (key == "name") cs.name = value;
                else if (key == "workshop_count") cs.workshop_count = stoi(value);
                else if (key == "working_workshop_count") cs.working_workshop_count = stoi(value);
                else if (key == "station_class") cs.station_class = value;
                else if (key == "created") cs.created = (value == "1");
            }
        }

        fin.close();

        // проверка загруженных данных
        if (p.created && (p.length <= 0 || p.diameter <= 0)) {
            throw runtime_error("Неверные данные трубы в файле");
        }

        if (cs.created && (cs.workshop_count <= 0 || cs.working_workshop_count < 0 ||
            cs.working_workshop_count > cs.workshop_count)) {
            throw runtime_error("Неверные данные КС в файле");
        }

        cout << "Данные успешно загружены из файла '" << filename << "'!\n";
        return true;
    }
    catch (const exception& e) {
        cout << "Ошибка при загрузке: " << e.what() << "\n";
        // Восстанавливаем исходные данные
        p = original_pipe;
        cs = original_cs;
        fin.close();
        return false;
    }
}

void ShowMenu(Pipe& p, CS& cs) {
    while (true) {
        cout << "\n=== ГЛАВНОЕ МЕНЮ ===\n"
            << "1. Добавить трубу\n"
            << "2. Добавить КС\n"
            << "3. Просмотр всех объектов\n"
            << "4. Редактировать трубу\n"
            << "5. Редактировать КС\n"
            << "6. Сохранить в файл\n"
            << "7. Загрузить из файла\n"
            << "0. Выход\n";

        int choice = getIntegerInput("Выберите действие: ", 0, 7);

        switch (choice) {
        case 1:
            createPipe(p);
            break;
        case 2:
            createCS(cs);
            break;
        case 3:
            showPipe(p);
            showCS(cs);
            break;
        case 4: editPipe(p); break;
        case 5: editCS(cs); break;
        case 6: saveToFile(p, cs); break;
        case 7: loadFromFile(p, cs); break;
        case 0:
            cout << "Выход из программы. До свидания!\n";
            return;
        default:
            cout << "Неверный выбор! Пожалуйста, введите число от 0 до 7.\n";
        }
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    cout << " Ппрограмма для учета труб и компрессорных станций \n";
    Pipe truba;
    CS comp_station;
    ShowMenu(truba, comp_station);
    return 0;
}