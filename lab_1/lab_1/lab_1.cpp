#include <iostream>
#include <string>
#include <map>
#include <windows.h>
#include <stdexcept>

const std::string alphafit_ru_low = "абвгдеёжзийклмнопрстуфхцчшщъыьэюя";
const std::string alphafit_ru_up = "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ";
const int alphafit_len = 33;

// Тут шифрация типа елси символ в алфавите, то тыры пыры, если нет, то пофиг
std::string encrypt(const std::string& text, int key) {
    std::string result = text;
    char simbol = NULL;
    int new_position = 0;

    for (int i = 0; i < result.length(); i++) {

        simbol = result[i];

        int position = alphafit_ru_low.find(simbol);
        if (position != std::string::npos) {
            int new_position = (position + key) % alphafit_len;
            if (new_position < 0) new_position += alphafit_len;
            result[i] = alphafit_ru_low[new_position];
            continue;
        }
        position = alphafit_ru_up.find(simbol);
        if (position != std::string::npos) {
            int new_position = (position + key) % alphafit_len;
            if (new_position < 0) new_position += alphafit_len;
            result[i] = alphafit_ru_up[new_position];
            continue;
        }
    }
    return result;
}

// шифрация, ток с минусом
std::string decrypt(const std::string& text, int key) {
    return encrypt(text, -key);
}

// подумал мб надо так сделать, чтоб в функции отдельной проверка и выбор действия
std::string mode(std::map<std::string, std::string> args) {
    std::string result;
    int offset_val = std::stoi(args["offset"]);

    if (args["mode"] == "шифрация") {
        result = encrypt(args["text"], offset_val);
    }
    if (args["mode"] == "дешифрация") {
        result = decrypt(args["text"], offset_val);
    }

    return result;
}

// Пустые ли эти фигни
int pusto(const std::map<std::string, std::string>& args) {
    if (args.find("text") == args.end()) {
        std::cerr << "Error: Текст не указан." << std::endl;
        return 1;
    }
    if (args.find("mode") == args.end()) {
        std::cerr << "Error: Действие не указано." << std::endl;
        return 1;
    }
    if (args.find("offset") == args.end()) {
        std::cerr << "Error: Ключ не указан." << std::endl;
        return 1;
    }
    return 0;
}

// Было лень самому писать это, но вроде норм
void print_help(const char* program_name) {
    std::cerr << "Программа для шифрования/дешифрования текста шифром Цезаря (русский алфавит)." << std::endl;
    std::cerr << "Использование: " << program_name << " [ПАРАМЕТРЫ]" << std::endl;
    std::cerr << std::endl;
    std::cerr << "Обязательные параметры:" << std::endl;
    std::cerr << "  --text <строка>         Текст для шифрования или дешифрования. Заключайте в кавычки, если содержит пробелы." << std::endl;
    std::cerr << "  --mode <режим>          Режим работы: \"шифрация\" для шифрования, \"дешифрация\" для дешифрования." << std::endl;
    std::cerr << "  --offset <число>        Смещение (ключ) для шифра Цезаря (целое число)." << std::endl;
    std::cerr << std::endl;
    std::cerr << "Дополнительные параметры:" << std::endl;
    std::cerr << "  --help                  Показать это справочное сообщение и выйти." << std::endl;
    std::cerr << std::endl;
    std::cerr << "Пример использования:" << std::endl;
    std::cerr << "  " << program_name << " --text \"привет\" --mode шифрация --offset 3" << std::endl;
    std::cerr << "  " << program_name << " --text \"сулгет\" --mode дешифрация --offset 3" << std::endl;
    std::cerr << "  " << program_name << " --help" << std::endl;
}


std::map<std::string, std::string> interactive_input() {
    std::map<std::string, std::string> args;
    std::string input;

    // Ввод текста
    std::cout << "Введите текст для обработки: ";
    std::getline(std::cin, input);
    args["text"] = input;

    // Ввод режима
    while (true) {
        std::cout << "Выберите режим (1 - шифрация, 2 - дешифрация): ";
        std::getline(std::cin, input);
        if (input == "1") {
            args["mode"] = "шифрация";
            break;
        }
        else if (input == "2") {
            args["mode"] = "дешифрация";
            break;
        }
        else {
            std::cout << "Ошибка: введите 1 или 2" << std::endl;
        }
    }

    // Ввод ключа
    while (true) {
        std::cout << "Введите ключ (смещение, целое число): ";
        std::getline(std::cin, input);
        try {
            std::stoi(input);
            args["offset"] = input;
            break;
        }
        catch (const std::invalid_argument& e) {
            std::cout << "Ошибка: ключ должен быть целым числом. Попробуйте снова." << std::endl;
        }
    }

    std::cout << std::endl;
    return args;
}


int main(int argc, char* argv[]) {

    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::map<std::string, std::string> args;

    // если хелр был то нафиг, вывод справки и все
    for (int i = 1; i < argc; ++i) {
        std::string arg_str = argv[i];
        if (arg_str == "--help") {
            print_help(argv[0]);
            return 0;
        }
    }
    
    if (argc == 1) {
        args = interactive_input();
    }
    else { 
            for (int i = 1; i < argc; i += 2) { // тут к i прибавлять, чтоб через фигнюшку перепргнуть
            std::string arg = argv[i];

            if (arg == "--text") {
                if (i + 1 < argc && std::string(argv[i + 1]).rfind("--", 0) != 0) { // это надо если другой параметр в параметр щаписываться будет, во
                    args["text"] = argv[i + 1];
                    std::cout << "text: " << args["text"] << std::endl;
                }
                else {
                    // ошибка -Ю справка
                    std::cerr << "Error: Для параметра --text не указано значение или указан другой параметр." << std::endl;
                    print_help(argv[0]);
                    return 1;
                }
            }
            else if (arg == "--mode") {
                if (i + 1 < argc && std::string(argv[i + 1]).rfind("--", 0) != 0) {
                    std::string modeCmd = argv[i + 1];
                    if (modeCmd == "шифрация" || modeCmd == "дешифрация") {
                        args["mode"] = modeCmd;
                        std::cout << "mode: " << args["mode"] << std::endl;
                    }
                    else {
                        std::cerr << "Error: Недопустимое значение для параметра --mode. Ожидается \"шифрация\" или \"дешифрация\"." << std::endl;
                        print_help(argv[0]);
                        return 1;
                    }
                }
                else {
                    std::cerr << "Error: Для параметра --mode не указано значение или указан другой параметр." << std::endl;
                    print_help(argv[0]);
                    return 1;
                }
            }
            else if (arg == "--offset") {
                if (i + 1 < argc && std::string(argv[i + 1]).rfind("--", 0) != 0) {
                    std::string keyCmd = argv[i + 1];
                    // Д фиг знает, мб не надо через трай
                    try {
                        std::stoi(keyCmd); // если что жто в инт тыр пыр 
                        args["offset"] = keyCmd;
                        std::cout << "offset: " << args["offset"] << std::endl;
                    }
                    catch (const std::invalid_argument& e) {
                        std::cerr << "Error: Значение ключа --offset ('" << keyCmd << "') не является целым числом." << std::endl;
                        print_help(argv[0]);
                        return 1;
                    }
                }
                else {
                    std::cerr << "Error: Для параметра --offset не указано значение или указан другой параметр." << std::endl;
                    print_help(argv[0]);
                    return 1;
                }
            }
            else {
                std::cerr << "Error: Неизвестный параметр '" << arg << "'" << std::endl;
                print_help(argv[0]);
                return 1;
            }
        }
    }
   

    // Проверка на пустоту
    if (pusto(args) != 0) {
        print_help(argv[0]);
        return 1;
    }

    // По выбранному моду результат
    args["result"] = mode(args);

    std::cout << "Result: " << args["result"] << std::endl;
    return 0;
}